# Stage 130 设计说明：Hexahedron Cell

## 目标

Stage 130 加入轻量 `vtkHexahedron`，表达六面体 cell 的基础几何访问。

Stage 129 已经加入四面体 cell：

```text
vtkTetra = 4 个点 + bounds + center + volume
```

Stage 130 加入另一个常见三维 cell：

```text
vtkHexahedron = 8 个点 + bounds + center + 轴对齐体积
```

## 为什么这样设计

`vtkUnstructuredGrid` 可以保存任意 cell 类型和 point id 列表，但它本身不应该把每种 cell 的几何逻辑都写死。

因此具体 cell 类负责解释自己的点：

```text
vtkTetra       解释 4 点四面体
vtkHexahedron  解释 8 点六面体
```

真实 VTK 中，六面体会支持插值、参数坐标、求导、相交等复杂操作。当前阶段只保留最基础的可读几何。

## 主要接口

```text
vtkHexahedron::GetCellType()
vtkHexahedron::GetNumberOfPoints()
vtkHexahedron::SetPoint(pointId, x, y, z)
vtkHexahedron::GetPoint(pointId)
vtkHexahedron::GetBounds()
vtkHexahedron::GetCenter()
vtkHexahedron::ComputeAxisAlignedVolume()
```

当前实现不引入复杂 `vtkCell` 基类，保持代码短小。

## 点顺序

测试使用标准单位六面体点顺序：

```text
0: (0, 0, 0)
1: (1, 0, 0)
2: (1, 1, 0)
3: (0, 1, 0)
4: (0, 0, 1)
5: (1, 0, 1)
6: (1, 1, 1)
7: (0, 1, 1)
```

这个顺序和前面 structured grid cell 的 8 个角点顺序保持一致。

## bounds

`GetBounds()` 扫描 8 个点：

```text
for point in Points:
  bounds.AddPoint(point)
```

这让六面体可以先具备最基本的空间范围查询。

## 中心点

中心点用 8 个点平均：

```text
center = (p0 + p1 + ... + p7) / 8
```

对单位六面体，中心点是：

```text
(0.5, 0.5, 0.5)
```

## 体积

当前只实现 `ComputeAxisAlignedVolume()`：

```text
volume = (bounds.max.x - bounds.min.x)
       * (bounds.max.y - bounds.min.y)
       * (bounds.max.z - bounds.min.z)
```

这适合当前测试中的轴对齐单位立方体。

任意扭曲六面体的真实体积计算更复杂，不放在本阶段，避免把学习重点从 cell 结构转移到数值几何。

## 和前一阶段的关系

Stage 129：

```text
vtkTetra
VTK_TETRA
```

Stage 130：

```text
vtkHexahedron
VTK_HEXAHEDRON
```

这两个类为后续 `vtkGenericCell` 提供基础：generic cell 可以根据 cell type 选择不同的具体 cell 类。

## 目前没有做什么

```text
不支持任意扭曲六面体精确体积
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
vtkHexahedron 报告 VTK_HEXAHEDRON 类型
六面体点数为 8
8 个点可写可读
越界点读写失败
bounds 扫描 8 个点
center 等于 8 点平均
单位六面体轴对齐体积为 1
stage129 的 tetra 测试继续保留
```

## 学习价值

这一阶段继续强化一个设计边界：

```text
网格容器保存拓扑
cell 类解释几何
```

`vtkHexahedron` 和 `vtkTetra` 并列出现后，后续就可以自然引入统一访问层：

```text
vtkGenericCell
```

这也是阅读真实 VTK 非结构网格代码时经常遇到的抽象关系。
