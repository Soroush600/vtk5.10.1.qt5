# Stage 129 设计说明：Tetra Cell

## 目标

Stage 129 加入轻量 `vtkTetra`，表达四面体 cell 的基础几何访问。

Stage 128 已经让 `vtkUnstructuredGrid` 能保存：

```text
点数组
cell type
cell point id list
```

但它还没有具体 cell 类。Stage 129 先把四面体作为一个独立 cell 几何对象提炼出来：

```text
vtkTetra = 4 个点 + 四面体几何方法
```

## 为什么这样设计

`vtkUnstructuredGrid` 是容器：

```text
保存点
保存 cell 连接关系
保存 cell 类型
```

`vtkTetra` 是 cell 几何类：

```text
知道自己有 4 个点
知道如何计算 bounds
知道如何计算 center
知道如何计算 volume
```

真实 VTK 中，unstructured grid 保存拓扑和数据；具体 cell 类负责几何访问、插值、求导、交点等操作。

Stage 129 只提炼最容易观察的一部分。

## 主要接口

```text
vtkTetra::GetCellType()
vtkTetra::GetNumberOfPoints()
vtkTetra::SetPoint(pointId, x, y, z)
vtkTetra::GetPoint(pointId)
vtkTetra::GetBounds()
vtkTetra::GetCenter()
vtkTetra::ComputeVolume()
```

当前 `vtkTetra` 不继承复杂 cell 基类，保持教学代码短小。

## 点顺序

当前阶段只要求四面体有 4 个点：

```text
point 0
point 1
point 2
point 3
```

测试使用标准单位四面体：

```text
p0 = (0, 0, 0)
p1 = (1, 0, 0)
p2 = (0, 1, 0)
p3 = (0, 0, 1)
```

## bounds

`GetBounds()` 扫描四个点：

```text
for point in Points:
  bounds.AddPoint(point)
```

这和前面 `vtkUnstructuredGrid` 的 bounds 思路一致，只是范围缩小到一个 cell 内部。

## 中心点

四面体中心点用四个顶点平均：

```text
center = (p0 + p1 + p2 + p3) / 4
```

对单位四面体，中心点是：

```text
(0.25, 0.25, 0.25)
```

## 体积

四面体体积用三重积计算：

```text
a = p1 - p0
b = p2 - p0
c = p3 - p0
volume = abs(dot(a, cross(b, c))) / 6
```

单位四面体体积是：

```text
1 / 6
```

## 和前一阶段的关系

Stage 128 的 `vtkUnstructuredGrid` 可以保存一个 `VTK_TETRA` cell：

```text
cell type = VTK_TETRA
point ids = [p0, p1, p2, p3]
```

Stage 129 加入 `vtkTetra`，让这个 cell 类型开始拥有自己的几何解释。

当前还没有把 `vtkUnstructuredGrid` 自动转换成 `vtkTetra` 对象，这会留给后续 `vtkGenericCell` 或 cell 访问阶段。

## 目前没有做什么

```text
不支持插值函数
不支持 parametric coordinates
不支持 EvaluatePosition
不支持 Derivatives
不支持 IntersectWithLine
不接入 vtkUnstructuredGrid::GetCell()
不引入 vtkCell 基类
```

这些内容会继续拆到后续 stage。

## 测试方法

测试覆盖：

```text
vtkTetra 报告 VTK_TETRA 类型
四面体点数为 4
四个点可写可读
越界点读写失败
bounds 扫描四个点
center 等于四点平均
单位四面体体积接近 1/6
stage128 的 unstructured grid 测试继续保留
```

## 学习价值

这一阶段的重点是区分两种职责：

```text
vtkUnstructuredGrid 负责保存网格拓扑
vtkTetra            负责解释一个四面体 cell 的几何
```

这对阅读真实 VTK 很关键。很多 filter 并不是直接在 cell type 常量上写所有逻辑，而是通过 cell 对象或 generic cell 接口访问具体几何行为。

Stage 129 先让一个 cell 类型独立成类，为后续 `vtkHexahedron` 和 `vtkGenericCell` 做准备。
