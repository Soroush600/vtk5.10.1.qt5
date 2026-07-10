# Stage 125 设计说明：Structured Grid

## 目标

Stage 125 加入轻量 `vtkStructuredGrid`，表达结构化点集。

这一阶段的核心目标是把 `vtkImageData` 之后的另一类规则数据集单独提炼出来：

```text
vtkStructuredGrid = 规则 i/j/k 拓扑 + 显式点坐标
```

它和 `vtkImageData` 都有 `dimensions`，但几何表达方式不同。

## 为什么这样设计

`vtkImageData` 的点坐标是隐式计算的：

```text
point(i,j,k) = origin + (i,j,k) * spacing
```

`vtkStructuredGrid` 的点坐标是显式保存的：

```text
point(i,j,k) -> Points[pointId]
```

也就是说，StructuredGrid 仍然保留规则拓扑：

```text
i / j / k
dimensions
x-fastest point id
structured cell count
```

但它允许每个点落在不规则的空间位置上。这样可以表达弯曲网格、贴体网格、非线性变形后的规则拓扑数据。

## 主要接口

```text
vtkStructuredGrid::AllocatePoints(x, y, z)
vtkStructuredGrid::GetDimension(axis)
vtkStructuredGrid::ComputePointId(i, j, k)
vtkStructuredGrid::SetPoint(i, j, k, x, y, z)
vtkStructuredGrid::GetPoint(i, j, k)
vtkStructuredGrid::GetNumberOfPoints()
vtkStructuredGrid::GetNumberOfCells()
vtkStructuredGrid::GetBounds()
vtkStructuredGrid::GetDataObjectType()
```

当前实现继承 `vtkDataSet`，并通过 `VTK_STRUCTURED_GRID` 报告数据对象类型。

## 点编号规则

本阶段采用和 image 类似的 x-fastest 顺序：

```text
pointId = (k * dimY + j) * dimX + i
```

这让三维结构索引可以映射到一维点数组。

## cell 数量

结构化网格的 cell 数由 dimensions 推导：

```text
xCells = dimX - 1
yCells = dimY - 1
zCells = dimZ - 1
```

为了保留单层二维网格的教学便利，当前阶段沿用 `vtkImageData` 的简化规则：

```text
如果 dimZ == 1，则 zCells 按 1 处理
```

因此 `3 x 2 x 2` 的网格有：

```text
(3 - 1) * (2 - 1) * (2 - 1) = 2 cells
```

## bounds 计算

`vtkStructuredGrid` 的 bounds 不能只看 origin 和 spacing，因为点坐标是显式的。

当前实现扫描所有点：

```text
for each point:
  bounds.AddPoint(point)
```

这和 `vtkImageData` 的 bounds 形成对比：

```text
vtkImageData        用 origin / spacing / dimensions 推导 bounds
vtkStructuredGrid   扫描显式 Points 得到 bounds
```

## 和前一阶段的关系

Stage 121 到 124 建立了 image 数据链路：

```text
vtkImageData
vtkImageSliceMapper
vtkImageColorMapper
```

Stage 125 开始进入更多 VTK 数据集类型：

```text
vtkStructuredGrid
```

这为后续 `RectilinearGrid`、`UnstructuredGrid` 和通用数据集处理打基础。

## 目前没有做什么

```text
不支持 cell 查询
不支持 GetCell()
不支持 point data / cell data 专门接入
不支持 blanking / visibility mask
不支持 structured extent
不支持 ghost cell
不支持 structured grid mapper
```

这些内容适合继续拆到后续阶段。

## 测试方法

测试覆盖：

```text
vtkStructuredGrid 类型识别
继承 vtkDataSet
报告 VTK_STRUCTURED_GRID 数据类型
非法 dimensions 分配失败
合法 dimensions 分配显式点数组
dimensions 可以读取
点数等于 dimX * dimY * dimZ
cell 数由结构化拓扑推导
x-fastest point id 计算正确
越界 point id 返回 -1
SetPoint / GetPoint 保存显式坐标
越界点读写被拒绝
bounds 扫描所有显式点
```

## 学习价值

这一阶段的重点是理解 VTK 数据集的一个核心分层：

```text
拓扑是否规则
几何是否规则
```

`vtkImageData` 是拓扑规则、几何也规则。

`vtkStructuredGrid` 是拓扑规则、几何不一定规则。

这能帮助阅读真实 VTK 源码时区分：

```text
索引空间
点坐标空间
数据集拓扑
渲染前的几何展开
```
