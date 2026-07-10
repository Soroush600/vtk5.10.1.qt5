# Stage 126 设计说明：Structured Grid Cell Query

## 目标

Stage 126 在 `vtkStructuredGrid` 上加入最小 cell 查询能力。

Stage 125 已经能保存：

```text
dimensions
显式点坐标
point id
bounds
```

Stage 126 继续补上结构化拓扑中最关键的 cell 关系：

```text
cell i/j/k -> cell id
cell id -> 8 个角点 point id
point id -> 相邻 cell id 列表
```

## 为什么这样设计

`vtkStructuredGrid` 的特点是：

```text
点坐标显式保存
cell 拓扑由 dimensions 隐式推导
```

因此它不需要像 `vtkPolyData` 那样保存每个 cell 的 point id 列表。只要知道 cell 的结构化索引，就能计算出 8 个角点。

这正是结构化数据集的核心优势：

```text
用少量 dimensions 信息表达大量规则拓扑连接。
```

## 主要接口

```text
vtkStructuredGrid::ComputeCellId(i, j, k)
vtkStructuredGrid::GetCellPointId(cellId, corner)
vtkStructuredGrid::GetPointCellIds(pointId)
```

这些接口仍然保持教学粒度，只支持结构化六面体 cell 的基础查询。

## cell id 编号

cell id 和 point id 一样采用 x-fastest 顺序：

```text
cellId = (k * yCells + j) * xCells + i
```

其中：

```text
xCells = dimX - 1
yCells = dimY - 1
zCells = dimZ - 1
```

当前阶段继续保留单层二维网格的简化规则：

```text
如果 dimZ == 1，则 zCells 按 1 处理
```

## cell 的 8 个角点

当前采用固定角点顺序：

```text
0: (i,   j,   k)
1: (i+1, j,   k)
2: (i+1, j+1, k)
3: (i,   j+1, k)
4: (i,   j,   k+1)
5: (i+1, j,   k+1)
6: (i+1, j+1, k+1)
7: (i,   j+1, k+1)
```

`GetCellPointId(cellId, corner)` 会先把 `cellId` 反解成 `i/j/k`，再根据角点偏移计算 point id。

## point 到 cell 的反查

`GetPointCellIds(pointId)` 会把一维 point id 反解成点的 `i/j/k`，然后枚举这个点周围最多 8 个可能 cell：

```text
ci in [i-1, i]
cj in [j-1, j]
ck in [k-1, k]
```

每个候选 cell 都交给 `ComputeCellId()` 过滤越界情况。

这样角点、边界点、内部点都会自然得到不同数量的相邻 cell。

## 和前一阶段的关系

Stage 125 关注结构化点集本身：

```text
points
dimensions
bounds
```

Stage 126 开始使用 dimensions 推导拓扑关系：

```text
cells
cell corners
point-cell adjacency
```

这为后续 `GetCell()`、网格遍历、cell data 映射和结构化网格 mapper 铺路。

## 目前没有做什么

```text
不创建 vtkCell 对象
不支持真实 hexahedron 类
不支持 cell bounds
不支持 cell data 查询
不支持 point data / cell data 插值
不支持二维 quad cell 的专门角点数
不支持 ghost cell
```

这些内容可以在后续 stage 继续拆开。

## 测试方法

测试覆盖：

```text
3 x 3 x 2 structured grid 有 4 个 cell
cell id 按 x-fastest 顺序计算
越界 cell i/k 返回 -1
cell 0 的 8 个角点 point id 正确
越界 cell id / corner 返回 -1
角点 point 只关联 1 个 cell
内部面点关联 4 个 cell
非法 point id 返回空 cell 列表
stage125 的 structured grid 基础测试继续保留
```

## 学习价值

这一阶段展示了 VTK 结构化数据集和非结构化数据集的关键差异：

```text
StructuredGrid 不显式保存 cell 连接关系，而是从 dimensions 推导。
```

这对阅读真实 VTK 源码很重要。很多结构化网格算法的性能优势，都来自这种隐式拓扑：

```text
少存储
快速索引
可直接根据 i/j/k 找邻域
```

Stage 126 先把这些关系写成可读的小函数，方便后续和 `vtkUnstructuredGrid` 的显式 cell 存储做对比。
