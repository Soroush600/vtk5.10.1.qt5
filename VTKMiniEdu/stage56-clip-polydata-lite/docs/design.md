# Stage 56 设计说明：Clip PolyData Lite

## 目标

Stage 56 新增轻量裁剪 filter：

```text
vtkClipPolyData
```

它用一个平面判断三角形是否保留：三个顶点都在平面正侧时保留，否则丢弃。

## 为什么需要这个阶段

裁剪是 VTK 中常见的数据处理操作。完整裁剪会在穿过平面的边上插值生成新点，并重建新的三角形。这个过程较复杂。

教学版先实现最小版本：

```text
plane classify triangle
keep or discard
```

这样能先看清 implicit function / plane / filter 的协作关系。

## 主要设计

新增文件：

```text
MiniVTK/vtkClipPolyData.h
```

核心接口：

```text
SetInputData()
SetPlane(origin, normal)
Update()
GetOutput()
```

平面判断：

```text
distance = dot(point - origin, normal)
distance >= 0 表示正侧
```

处理流程：

```text
复制所有输入点
遍历所有 triangle
如果三个点都在正侧，复制该 triangle
否则丢弃
```

## 这样设计的好处

- 用很少代码展示 plane clipping 的基本分类。
- 为下一阶段抽出 `vtkPlane` / implicit function 做准备。
- 不引入切边插值，避免一次性扩大过多源码。
- 输出仍然是合法 `vtkPolyData`，可以继续接 mapper。

## 做了哪些简化

Stage 56 暂时不实现：

```text
穿过平面的三角形切割
生成新交点
保留负侧 InsideOut
裁剪标量
point data/cell data 插值
使用 vtkImplicitFunction
```

当前只实现：

```text
平面正侧分类
完全正侧三角形保留
完全或部分负侧三角形丢弃
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage56.cpp
```

再看源码：

```text
MiniVTK/vtkClipPolyData.h
```

这一阶段的重点是理解裁剪 filter 的第一步不是 OpenGL 剪裁，而是对输入数据本身做几何分类。
