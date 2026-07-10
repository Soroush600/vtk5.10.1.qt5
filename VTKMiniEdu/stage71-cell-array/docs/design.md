# Stage 71 设计说明：Cell Array

## 目标

Stage 71 新增最小 `vtkCellArray`：

```text
vtkCellArray
```

它用可变长度的 point id 列表表达 cell，并让 `vtkPolyData` 的 lines 开始暴露这个通用结构。

## 为什么需要这个阶段

前面 `vtkPolyData` 里分别保存：

```text
Vertices
Lines
Triangles
Quads
```

这种写法直观，但不接近真实 VTK 的数据模型。真实 VTK 会用 cell array 保存一组 cell，每个 cell 是若干 point id。

Stage 71 先引入这个容器，但只接入 lines，避免一次性改动 mapper、reader、writer、filter。

## 主要设计

新增文件：

```text
MiniVTK/vtkCellArray.h
```

核心接口：

```text
InsertNextCell(numberOfIds, ids)
GetNumberOfCells()
GetNumberOfIds(cellIndex)
GetId(cellIndex, pointIndex)
Reset()
```

`vtkPolyData` 新增：

```text
vtkCellArray LineCells
GetLines()
```

`AddLine(a, b)` 现在同时写入旧的 `Lines` 数组和新的 `LineCells`。

## 这样设计的好处

- 学习者可以清楚看到 cell array 的最小数据形态。
- 旧的 line 渲染路径暂时不受影响。
- 后续 polyline、polygon、cell type 可以自然建立在 `vtkCellArray` 上。
- 测试可以直接验证可变长度 cell 的 point id 保存。

## 做了哪些简化

Stage 71 暂时不实现：

```text
VTK 真实紧凑内存布局
遍历器 API
SetCells()
深拷贝/浅拷贝
所有 primitive 全部迁移到 vtkCellArray
```

当前只实现：

```text
vector<vector<int>> 存储
按 cell/point 下标读取
PolyData lines 暴露 vtkCellArray
Clear 清空 LineCells
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage71.cpp
```

再看源码：

```text
MiniVTK/vtkCellArray.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解：cell array 不是点坐标数组，而是一组“哪些点组成一个 cell”的索引列表。
