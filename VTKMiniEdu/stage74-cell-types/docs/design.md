# Stage 74 设计说明：Cell Types

## 目标

Stage 74 加入 VTK 风格 cell type 常量，并让 `vtkPolyData` 能按全局 cell id 查询类型：

```text
GetNumberOfCells()
GetCellType(cellId)
```

## 为什么需要这个阶段

前几个阶段已经能保存多种 cell：

```text
vertex
line
polyline
triangle
quad
polygon
```

但它们仍然分散在不同数组里。真实 VTK 中，很多逻辑需要先知道一个 cell 的类型，再决定如何解释它的 point ids。

因此 Stage 74 先建立类型记录：

```text
全局 cell id -> cell type
```

## 主要设计

`vtkTypes.h` 新增常量：

```text
VTK_EMPTY_CELL
VTK_VERTEX
VTK_LINE
VTK_POLY_LINE
VTK_TRIANGLE
VTK_POLYGON
VTK_QUAD
```

`vtkPolyData` 新增：

```text
std::vector<int> CellTypes
GetNumberOfCells()
GetCellType(cellId)
```

每个 Add cell API 都会追加一个类型：

```text
AddVertex()   -> VTK_VERTEX
AddLine()     -> VTK_LINE
AddPolyline() -> VTK_POLY_LINE
AddTriangle() -> VTK_TRIANGLE
AddQuad()     -> VTK_QUAD
AddPolygon()  -> VTK_POLYGON
```

## 这样设计的好处

- 学习者可以看到 VTK cell type 的基本作用。
- 不改动已有点线面存储结构，阶段变化保持集中。
- 为后续 cell data、global cell id 映射和统一 cell 访问做准备。
- 无效 cell id 返回 `VTK_EMPTY_CELL`，调用方有明确兜底值。

## 做了哪些简化

Stage 74 暂时不实现：

```text
从全局 cell id 反查具体数组下标
vtkCell 对象
vtkGenericCell
所有 VTK cell type
cell type 与 vtkCellArray 的统一布局
```

当前只实现：

```text
常用 cell type 常量
按插入顺序记录类型
GetNumberOfCells()
GetCellType()
Clear 清空类型记录
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage74.cpp
```

再看源码：

```text
MiniVTK/vtkTypes.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解：cell type 是解释 cell point ids 的前置信息，它告诉后续代码这个 cell 应该被当作点、线、面还是其他结构。
