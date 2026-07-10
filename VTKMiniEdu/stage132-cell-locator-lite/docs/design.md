# Stage 132 设计说明：Cell Locator Lite

## 目标

Stage 132 加入轻量 `vtkCellLocator`，用 cell bounds 加速 cell 查找的概念。

当前实现只支持 `vtkUnstructuredGrid`，并只做最小版本：

```text
输入 unstructured grid
为每个 cell 计算 bounds
按查询点查找第一个包含该点的 cell bounds
```

## 为什么这样设计

真实 VTK 的 cell locator 会建立空间索引，用来加速：

```text
找包含点的 cell
找最近 cell
射线与 cell 相交
局部邻域查询
```

这些功能背后通常有空间划分结构，例如 bucket、kd-tree、octree 等。

Stage 132 不直接进入复杂空间结构，而是先提炼最核心的准备步骤：

```text
每个 cell 先有一个 bounds
查询时先用 bounds 做候选过滤
```

这是理解 locator 的第一层。

## 主要接口

```text
vtkCellLocator::SetDataSet(grid)
vtkCellLocator::GetDataSet()
vtkCellLocator::BuildLocator()
vtkCellLocator::GetNumberOfCells()
vtkCellLocator::FindCell(x, y, z)
vtkCellLocator::GetCellBounds(cellId)
```

## 构建 locator

`BuildLocator()` 会遍历输入网格的所有 cell：

```text
for each cell:
  bounds.Reset()
  for each point id in cell:
    bounds.AddPoint(grid.GetPoint(pointId))
  CellBounds.push_back(bounds)
```

当前阶段不保存树结构，只保存一个 bounds 数组。

## 查找 cell

`FindCell(x, y, z)` 会线性扫描所有 cached bounds：

```text
for each cell bounds:
  if point inside bounds:
    return cellId
return -1
```

这不是精确的几何包含测试。

对于四面体来说，点落在四面体 bounds 内，不代表点一定在四面体内部。当前阶段只做 bounds 级候选筛选，把精确判断留给后续阶段。

## 和前一阶段的关系

Stage 128-131 建立了：

```text
vtkUnstructuredGrid
vtkTetra
vtkHexahedron
vtkGenericCell
```

Stage 132 开始进入空间查询：

```text
vtkCellLocator
```

它使用 unstructured grid 的 cell point id 列表和点坐标，计算每个 cell 的空间范围。

## 目前没有做什么

```text
不做空间划分树
不做最近 cell 查询
不做射线相交
不做精确 point-in-cell 判断
不支持 structured grid
不支持增量更新
不使用 vtkGenericCell
```

这些内容可以在后续 stage 中继续拆开。

## 测试方法

测试覆盖：

```text
无输入时 BuildLocator() 失败
输入 unstructured grid 后可以构建 locator
为每个 cell 缓存一个 bounds
查询落在第一个 cell bounds 内的点返回 cell 0
查询落在第二个 cell bounds 内的点返回 cell 1
查询落在所有 bounds 外的点返回 -1
可以读取指定 cell 的 cached bounds
清空输入会清空 cached bounds
```

## 学习价值

这一阶段的重点是理解 locator 的第一步不是“精确求交”，而是“快速缩小候选范围”。

在真实 VTK 中，bounds 通常用于粗筛：

```text
先用 bounds 找候选 cell
再用具体 cell 几何做精确判断
```

Stage 132 只实现粗筛层，方便后续继续叠加 point-in-cell、nearest cell 或空间划分结构。
