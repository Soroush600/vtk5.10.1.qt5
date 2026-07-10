# Stage 75 设计说明：Cell Data Scalar Mapping

## 目标

Stage 75 让 mapper 支持 cell data 标量着色：

```text
polyData.GetCellData()->SetScalars(...)
vtkOpenGLPolyDataMapper
```

当没有 point scalars 时，mapper 会读取 cell scalars，并把 cell 的颜色复制到该 cell 生成的所有顶点。

## 为什么需要这个阶段

前面已经支持 point data scalar mapping。点标量适合表达每个点的连续属性。

但 VTK 也常用 cell data：

```text
每个三角形一个材料值
每个单元一个分类 id
每个面片一个区域编号
```

cell scalar 的语义是“这个 cell 整体一个值”。渲染时如果一个 triangle 生成 3 个顶点，那么这 3 个顶点应使用同一个颜色。

## 主要设计

mapper 的标量选择规则：

```text
优先使用 point scalars
没有 point scalars 时使用 cell scalars
```

新增逻辑：

```text
ComputeCellScalarRange()
triangle cell scalar -> 3 个相同颜色 tuple
```

颜色仍然通过已有 `vtkLookupTable` 映射：

```text
scalar -> vtkVec3 color -> ColorBuffer
```

## 这样设计的好处

- 保持 point data 和 cell data 的语义区别。
- 复用已有 lookup table 和 color buffer。
- 不改变 Actor/Property 的基础颜色路径。
- 为后续 cell id 到渲染 primitive 映射打基础。

## 做了哪些简化

Stage 75 暂时不实现：

```text
所有 cell 类型的 cell scalar 映射
point scalars 和 cell scalars 的显式选择开关
cell scalar 插值
cell id 到 primitive id 的完整反查
```

当前只实现：

```text
没有 point scalars 时使用 cell scalars
triangle cell scalar 复制到三个顶点
ColorBuffer 中保存每个顶点颜色
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage75.cpp
```

再看源码：

```text
MiniVTK/vtkCellData.h
MiniVTK/vtkDataSetAttributes.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

这一阶段的重点是理解：point data 是点上的属性，cell data 是单元上的属性，mapper 必须根据数据属性所在位置决定如何生成顶点颜色。
