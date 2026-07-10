# Stage 62 设计说明：PolyData Points Rendering

## 目标

Stage 62 给 `vtkPolyData` 增加最小 vertex cell，并让 mapper 能绘制独立点：

```text
vtkPolyData::AddVertex(pointId)
vtkOpenGLPolyDataMapper::GetPointVertexBuffer()
GL_POINTS
```

这里的重点是区分“点坐标”和“点 primitive”。

## 为什么需要这个阶段

`AddPoint()` 只是把三维坐标放进点表。这个点是否要显示，取决于是否有 cell 引用它。

真实 VTK 的 `vtkPolyData` 可以同时包含：

```text
Verts
Lines
Polys
Strips
```

Stage 61 已经让 Lines 进入 mapper。Stage 62 补上最小 Verts，让学习者看到：同一个点表可以被不同 cell 类型引用，mapper 再把这些 cell 转换成 OpenGL primitive。

## 主要设计

`vtkPolyData` 新增：

```text
Vertices
AddVertex()
GetNumberOfVertices()
GetVertex()
```

`vtkOpenGLPolyDataMapper` 新增：

```text
PointVertexBuffer
LastDrawPointVertexCount
GetPointVertexBuffer()
GetLastDrawPointVertexCount()
```

`BuildBufferObjects()` 现在有三条展开路径：

```text
Triangles -> VertexBuffer
Lines     -> LineVertexBuffer
Vertices  -> PointVertexBuffer
```

`Render()` 追加固定管线点绘制：

```text
glBegin(GL_POINTS)
  glVertex3d(...)
glEnd()
```

## 这样设计的好处

- 保持 point table 和 vertex cell 的概念分离，接近 VTK 的数据模型。
- 点、线、三角形三个 primitive 的缓冲互不混杂，便于阅读。
- 测试可以直接验证点 cell 数量和点缓冲数量。
- 为后续 `vtkCellArray` 和 cell type 统一表示做铺垫。

## 做了哪些简化

Stage 62 暂时不实现：

```text
点大小属性
点标量颜色
多个点组成的 verts cell
cell id 到渲染 primitive 的反查
现代 OpenGL glDrawArrays(GL_POINTS)
```

当前只实现：

```text
单点 vertex cell
点顶点缓冲
固定管线 GL_POINTS 绘制
点顶点数量测试
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage62.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkOpenGLPolyDataMapper.h
Demo/main.cpp
```

这一阶段的重点是理解：`vtkPolyData` 里的点表只是坐标仓库，真正决定如何渲染的是 cell。
