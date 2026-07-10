# Stage 128 设计说明：Unstructured Grid

## 目标

Stage 128 加入轻量 `vtkUnstructuredGrid` 骨架，表达非结构网格。

这一阶段的核心目标是从规则拓扑数据集进入显式拓扑数据集：

```text
vtkUnstructuredGrid = 显式点数组 + 显式 cell 列表
```

每个 cell 自己保存：

```text
cell type
point id list
```

## 为什么这样设计

前面几个数据集都依赖规则拓扑：

```text
vtkImageData        dimensions 推导点和 cell
vtkStructuredGrid   dimensions 推导 cell，点坐标显式
vtkRectilinearGrid  dimensions 推导 cell，坐标由 X/Y/Z 数组组合
```

`vtkUnstructuredGrid` 不再依赖 `i/j/k` 结构。

它允许一个数据集中混合不同 cell 类型：

```text
triangle
tetra
hexahedron
polygon
...
```

因此它必须显式保存每个 cell 的点连接关系。

## 主要接口

```text
vtkUnstructuredGrid::AddPoint(x, y, z)
vtkUnstructuredGrid::GetPoint(pointId)
vtkUnstructuredGrid::InsertNextCell(cellType, numberOfPointIds, pointIds)
vtkUnstructuredGrid::GetCellType(cellId)
vtkUnstructuredGrid::GetNumberOfCellPoints(cellId)
vtkUnstructuredGrid::GetCellPointId(cellId, localPointId)
vtkUnstructuredGrid::GetNumberOfPoints()
vtkUnstructuredGrid::GetNumberOfCells()
vtkUnstructuredGrid::GetBounds()
```

当前实现继承 `vtkDataSet`，并通过 `VTK_UNSTRUCTURED_GRID` 报告数据对象类型。

## 点存储

点以显式数组保存：

```text
Points[pointId] = vtkVec3(x, y, z)
```

`AddPoint()` 追加一个点并返回它的 point id。

越界 `GetPoint()` 返回零向量，保持 MiniVTK 前面阶段的容错风格。

## cell 存储

当前使用一个内部 `CellRecord`：

```text
CellRecord
  Type
  PointIds
```

`InsertNextCell()` 会先检查所有 point id 是否有效。

如果 cell 没有点，或者引用了不存在的 point id，则返回 `-1`，不插入 cell。

## bounds 计算

非结构网格的 bounds 来自所有显式点：

```text
for each point:
  bounds.AddPoint(point)
```

这和 `vtkStructuredGrid` 类似，因为两者都保存显式点坐标。

区别在于：

```text
StructuredGrid   cell 连接由 dimensions 推导
UnstructuredGrid cell 连接由每个 cell 的 point id 列表显式保存
```

## 和前一阶段的关系

Stage 127 完成了规则拓扑数据集的第三类：

```text
RectilinearGrid
```

Stage 128 开始进入非结构拓扑：

```text
UnstructuredGrid
```

这为后续具体 cell 类型打基础：

```text
stage129 tetra cell
stage130 hexahedron cell
stage131 generic cell
```

## 目前没有做什么

```text
不创建 vtkCell 子类
不实现 tetra 几何方法
不实现 hexahedron 几何方法
不支持 cell bounds
不支持 point 到 cell 的反查
不支持 cell data / point data 专门接入
不支持 unstructured grid mapper
不支持读取真实 .vtu / legacy vtk 文件
```

这些内容会继续拆到后续 stage。

## 测试方法

测试覆盖：

```text
vtkUnstructuredGrid 类型识别
继承 vtkDataSet
报告 VTK_UNSTRUCTURED_GRID 数据类型
新建网格点数和 cell 数为 0
AddPoint 追加显式点并返回 point id
GetPoint 读取点坐标
InsertNextCell 插入 triangle 和 tetra
GetCellType 读取 cell 类型
GetNumberOfCellPoints 读取 cell 的点数量
GetCellPointId 读取 cell 的局部点 id
越界 cell / point 查询失败
引用非法 point id 的 cell 被拒绝
bounds 扫描显式点
```

## 学习价值

这一阶段的重点是理解 VTK 数据模型中的另一个分界：

```text
规则拓扑 vs 显式拓扑
```

规则数据集可以用 dimensions 推导 cell 连接。

非结构网格必须显式保存 cell 类型和 point id 列表。

这会直接影响后续 mapper 和 filter 的写法：

```text
规则网格算法常按 i/j/k 遍历
非结构网格算法常按 cell list 遍历
```

Stage 128 先只搭出最小容器，后续再逐步加入具体 cell 行为。
