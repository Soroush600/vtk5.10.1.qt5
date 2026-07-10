# Stage 131 设计说明：Generic Cell

## 目标

Stage 131 加入轻量 `vtkGenericCell`，用统一接口访问不同具体 cell 类型。

前两个阶段已经有：

```text
vtkTetra       4 点四面体
vtkHexahedron  8 点六面体
```

Stage 131 提炼一个统一访问层：

```text
vtkGenericCell = cell type + copied points + common geometry access
```

## 为什么这样设计

真实 VTK 中，filter 常常需要处理不同 cell 类型。如果每个算法都直接判断 `VTK_TETRA`、`VTK_HEXAHEDRON` 并写一套访问逻辑，代码会很快膨胀。

`vtkGenericCell` 的作用是提供一个公共入口：

```text
GetCellType()
GetNumberOfPoints()
GetPoint(i)
GetBounds()
GetCenter()
```

这样调用方可以先用统一接口读取基础几何，再在必要时根据 cell type 进入更具体的逻辑。

## 主要接口

```text
vtkGenericCell::SetCell(const vtkTetra*)
vtkGenericCell::SetCell(const vtkHexahedron*)
vtkGenericCell::GetCellType()
vtkGenericCell::GetNumberOfPoints()
vtkGenericCell::GetPoint(pointId)
vtkGenericCell::GetBounds()
vtkGenericCell::GetCenter()
```

当前实现不持有原始 cell 指针，而是把 cell type 和点坐标复制到内部数组。

## 拷贝而不是引用

本阶段选择拷贝点坐标：

```text
vtkTetra / vtkHexahedron -> vtkGenericCell.Points
```

这样 `vtkGenericCell` 的生命周期更简单，不需要处理外部 cell 对象释放或修改后的同步问题。

这不是完整 VTK 的实现方式，只是教学版本中更容易阅读的折中。

## 空 cell

新建 `vtkGenericCell` 时：

```text
CellType = VTK_EMPTY_CELL
Points = empty
```

如果 `SetCell()` 传入空指针，generic cell 会清空自身并返回 `false`。

## bounds 和 center

`GetBounds()` 扫描内部点数组：

```text
for point in Points:
  bounds.AddPoint(point)
```

`GetCenter()` 对内部点求平均：

```text
center = sum(Points) / numberOfPoints
```

因此 tetra 和 hexahedron 都能通过同一套方法访问基础几何。

## 和前一阶段的关系

Stage 129/130：

```text
vtkTetra
vtkHexahedron
```

Stage 131：

```text
vtkGenericCell
```

这让后续 `vtkUnstructuredGrid::GetCell()` 或 locator/filter 可以先返回 generic cell，而不是让调用方直接面对每一种具体 cell 类。

## 目前没有做什么

```text
不继承 vtkCell
不支持多态 virtual cell API
不支持 SetCell(vtkUnstructuredGrid, cellId)
不支持插值函数
不支持 EvaluatePosition
不支持 Derivatives
不支持 IntersectWithLine
不保留具体 cell 对象指针
```

这些内容会继续拆到后续 stage。

## 测试方法

测试覆盖：

```text
新建 generic cell 为空 cell
可以从 vtkTetra 拷贝类型和点
generic tetra 暴露 4 个点
generic tetra 的 bounds 和 center 正确
可以从 vtkHexahedron 拷贝类型和点
generic hexahedron 暴露 8 个点
generic hexahedron 的 bounds 和 center 正确
空指针 SetCell 会失败并清空 cell
stage129/130 的 tetra/hexahedron 测试继续保留
```

## 学习价值

这一阶段的重点是理解 VTK 中“统一访问层”的必要性：

```text
具体 cell 类负责具体几何
generic cell 提供统一访问入口
算法可以先依赖 generic cell，减少对具体 cell 类型的耦合
```

这是后续 cell locator、filter、unstructured grid 遍历的基础。
