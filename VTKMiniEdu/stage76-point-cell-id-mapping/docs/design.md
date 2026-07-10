# Stage 76 设计说明：Point Cell Id Mapping

## 目标

Stage 76 在 mapper 中记录渲染顶点和原始数据 id 的关系：

```text
render vertex id -> input point id
render vertex id -> input cell id
```

当前先覆盖 triangle cell 的三角形顶点展开路径。

## 为什么需要这个阶段

`vtkPolyData` 中的一个 triangle cell 有 3 个 point id。mapper 构建 OpenGL buffer 时，会把它展开成 3 个连续的渲染顶点。

后续很多功能都需要知道这个渲染顶点来自哪里：

```text
拾取后高亮 cell
根据 cell id 查 cell data
根据 point id 查 point data
调试 mapper 展开结果
```

所以 Stage 76 建立最小 id 映射。

## 主要设计

`vtkOpenGLPolyDataMapper` 新增：

```text
MappedPointIds
MappedCellIds
GetNumberOfMappedVertexIds()
GetInputPointIdForVertex(vertexId)
GetInputCellIdForVertex(vertexId)
```

在 triangle 展开时同步记录：

```text
VertexBuffer tuple 0 -> point p0, cell 0
VertexBuffer tuple 1 -> point p1, cell 0
VertexBuffer tuple 2 -> point p2, cell 0
```

无效 render vertex id 返回 `-1`。

## 这样设计的好处

- 映射跟随 mapper 的真实展开结果，而不是猜测原始数据结构。
- 为 cell picking、selection highlight 和 cell data 映射打基础。
- 不改变 `vtkPolyData` 的存储，只增强渲染后端的调试/追踪能力。
- 测试可以直接验证 buffer tuple 与原始 id 的对应关系。

## 做了哪些简化

Stage 76 暂时不实现：

```text
line / point / polygon 的完整 id 映射
global cell id 到具体 cell array 的反查
primitive id 映射
GPU picking
```

当前只实现：

```text
triangle 顶点映射
render vertex -> point id
render vertex -> cell id
无效 id 返回 -1
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage76.cpp
```

再看源码：

```text
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解：mapper 展开数据后，渲染顶点的顺序已经不同于原始 cell 存储，必须显式保存映射关系。
