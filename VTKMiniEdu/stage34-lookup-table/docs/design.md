# Stage 34 设计说明：Lookup Table

## 目标

Stage 34 把 Stage 33 中写在 mapper 里的蓝红颜色映射提炼为独立对象：

```text
vtkLookupTable
```

并让 `vtkOpenGLPolyDataMapper` 支持：

```text
SetLookupTable()
GetLookupTable()
```

## 为什么需要这个阶段

Stage 33 已经证明 mapper 可以把点标量变成颜色，但颜色规则仍然写死在 mapper 里：

```text
最小值 -> 蓝色
最大值 -> 红色
```

真实 VTK 不会把所有颜色策略都硬编码进 mapper。原因很直接：

```text
同一份数据可能需要不同色表
多个 mapper 可能共享同一套色表
用户需要控制标量范围
越界值需要有明确颜色
```

所以 Stage 34 引入 `vtkLookupTable`，让“标量如何变成颜色”成为一个独立概念。

## 主要设计

### `vtkLookupTable`

新增文件：

```text
MiniVTK/vtkLookupTable.h
```

当前支持：

```text
SetTableRange(min, max)
GetTableRange(range)
SetColorRange(lowR, lowG, lowB, highR, highG, highB)
SetBelowRangeColor(r, g, b)
SetAboveRangeColor(r, g, b)
MapValue(value)
```

默认颜色仍然保持 Stage 33 的行为：

```text
低值：蓝色
高值：红色
```

### Mapper 接入

`vtkOpenGLPolyDataMapper` 新增成员：

```text
vtkLookupTable* LookupTable
```

颜色生成流程变为：

```text
如果用户设置了 LookupTable：
  使用用户提供的 LookupTable
否则：
  创建默认 LookupTable，范围来自当前 scalars 的 min/max
```

这样既保留 Stage 33 的默认行为，又允许用户自定义颜色规则。

## 这样设计的好处

- Mapper 不再硬编码具体颜色策略。
- 色表可以独立测试，学习成本更低。
- 多个 mapper 后续可以共享同一个 lookup table。
- 为用户自定义 scalar range 打下基础。
- Stage 34 仍然只处理线性色表，避免过早引入完整 VTK 色表系统。

## 做了哪些简化

Stage 34 暂时不实现：

```text
多段颜色表
Indexed lookup
annotation
alpha
NaN color
log scale
HSV 插值
Build() 表构建流程
vtkScalarsToColors 继承体系
引用计数接入
```

当前只实现：

```text
一个低值颜色
一个高值颜色
线性 RGB 插值
below-range 颜色
above-range 颜色
mapper 使用 LookupTable 生成 color buffer
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage34.cpp
```

它验证：

```text
LookupTable 可以线性插值颜色
低于范围的值使用 below-range color
高于范围的值使用 above-range color
Mapper 会使用 SetLookupTable() 指定的色表
```

再看源码：

```text
MiniVTK/vtkLookupTable.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

最重要的调用链是：

```text
mapper.PrepareModernResources()
  -> BuildBufferObjects()
       -> 选择 activeLookupTable
       -> activeLookupTable.MapValue(scalar)
       -> ColorBuffer.Upload()
```
