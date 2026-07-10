# Stage 127 设计说明：Rectilinear Grid

## 目标

Stage 127 加入轻量 `vtkRectilinearGrid`，表达非均匀坐标轴网格。

这一阶段的核心目标是实现第三种规则拓扑数据集：

```text
vtkRectilinearGrid = 规则 i/j/k 拓扑 + 三个一维坐标数组
```

它比 `vtkImageData` 更灵活，但比 `vtkStructuredGrid` 更节省点坐标存储。

## 为什么这样设计

三类数据集的区别可以这样看：

```text
vtkImageData        origin + spacing 推导所有点
vtkStructuredGrid   每个点都有显式 x/y/z 坐标
vtkRectilinearGrid  X/Y/Z 三个一维数组组合成点坐标
```

RectilinearGrid 的点坐标不是完全规则 spacing，也不是每个点都保存三元组。

它保存：

```text
XCoordinates[dimX]
YCoordinates[dimY]
ZCoordinates[dimZ]
```

点坐标按需组合：

```text
point(i,j,k) = (X[i], Y[j], Z[k])
```

这适合表达坐标轴方向不弯曲、但间距不均匀的网格。

## 主要接口

```text
vtkRectilinearGrid::AllocateCoordinates(x, y, z)
vtkRectilinearGrid::GetDimension(axis)
vtkRectilinearGrid::SetXCoordinate(index, value)
vtkRectilinearGrid::SetYCoordinate(index, value)
vtkRectilinearGrid::SetZCoordinate(index, value)
vtkRectilinearGrid::GetXCoordinate(index)
vtkRectilinearGrid::GetYCoordinate(index)
vtkRectilinearGrid::GetZCoordinate(index)
vtkRectilinearGrid::ComputePointId(i, j, k)
vtkRectilinearGrid::ComputeCellId(i, j, k)
vtkRectilinearGrid::GetPoint(i, j, k)
vtkRectilinearGrid::GetBounds()
```

当前实现继承 `vtkDataSet`，并通过 `VTK_RECTILINEAR_GRID` 报告数据对象类型。

## 点坐标

点坐标由三个坐标数组组合得到：

```text
x = XCoordinates[i]
y = YCoordinates[j]
z = ZCoordinates[k]
```

因此相同的 `i` 平面共享同一个 x 坐标，相同的 `j` 平面共享同一个 y 坐标，相同的 `k` 平面共享同一个 z 坐标。

## 拓扑编号

point id 仍然使用 x-fastest 顺序：

```text
pointId = (k * dimY + j) * dimX + i
```

cell id 也使用 x-fastest 顺序：

```text
cellId = (k * yCells + j) * xCells + i
```

这和 `vtkStructuredGrid` 保持一致。

## bounds 计算

`vtkRectilinearGrid` 的 bounds 来自三个坐标数组的最小值和最大值：

```text
min = (min(X), min(Y), min(Z))
max = (max(X), max(Y), max(Z))
```

当前实现不假设坐标数组一定单调递增，而是扫描数组求 min/max。

## 和前一阶段的关系

Stage 125/126 建立了 `vtkStructuredGrid`：

```text
规则拓扑
显式点坐标
cell 查询
```

Stage 127 加入 `vtkRectilinearGrid`：

```text
规则拓扑
分轴坐标数组
非均匀轴向间距
```

这样 MiniVTK 已经具备三种典型规则数据集的最小模型：

```text
ImageData
StructuredGrid
RectilinearGrid
```

## 目前没有做什么

```text
不支持坐标数组对象 vtkDataArray
不支持 SetXCoordinates(vtkDataArray*)
不支持 cell 角点查询
不支持 point data / cell data 专门接入
不支持 rectilinear grid mapper
不支持读取真实 VTK rectilinear 文件
```

这些内容可以在后续 stage 中继续拆分。

## 测试方法

测试覆盖：

```text
vtkRectilinearGrid 类型识别
继承 vtkDataSet
报告 VTK_RECTILINEAR_GRID 数据类型
非法 dimensions 分配失败
合法 dimensions 分配 X/Y/Z 坐标数组
dimensions、point count、cell count 正确
X/Y/Z 坐标可读写
越界坐标读写被拒绝
point id 和 cell id 使用 x-fastest 顺序
GetPoint(i,j,k) 从三个坐标数组组合坐标
bounds 来自 X/Y/Z 坐标数组范围
```

## 学习价值

这一阶段的重点是理解 VTK 数据集几何表达的中间形态：

```text
ImageData        几何完全规则
RectilinearGrid  每个轴可非均匀
StructuredGrid   每个点可任意移动
```

这能帮助阅读真实 VTK 时区分“规则拓扑”和“规则几何”：

```text
拓扑规则不代表几何一定等间距。
```

RectilinearGrid 正好处在 image 和 structured grid 之间，是理解 VTK 数据模型层次的一块关键拼图。
