# Stage 61 设计说明：PolyData Lines Rendering

## 目标

Stage 61 让 `vtkPolyData` 中已经存在的 line cell 真正进入 OpenGL mapper：

```text
vtkPolyData::AddLine()
vtkOpenGLPolyDataMapper::BuildBufferObjects()
vtkOpenGLPolyDataMapper::Render()
```

上一阶段之前，线段只保存在数据对象里，mapper 只展开 triangle。这个阶段补上线段渲染路径。

## 为什么这样设计

VTK 的 `vtkPolyData` 不只表示三角面，也可以表示点、线、面等多种 cell。真实 VTK 的 mapper 会根据不同 primitive 组织不同的绘制批次。

教学版这里先只处理最小线段：

```text
一个 line cell = 两个 point id
两个 point id = 两个三维坐标
两个三维坐标 = GL_LINES 的两个顶点
```

这样可以把“数据对象里的 cell”和“OpenGL 需要的顶点流”之间的转换关系讲清楚。

## 主要设计

`vtkOpenGLPolyDataMapper` 新增：

```text
LineVertexBuffer
LastDrawLineVertexCount
GetLineVertexBuffer()
GetLastDrawLineVertexCount()
```

`BuildBufferObjects()` 现在分两条路径展开数据：

```text
Triangles -> VertexBuffer / NormalBuffer / ColorBuffer
Lines     -> LineVertexBuffer
```

`Render()` 中继续用固定管线绘制三角形，然后追加：

```text
glBegin(GL_LINES)
  glVertex3d(...)
glEnd()
```

## 这样设计的好处

- 三角形和线段的缓冲分开，便于阅读 OpenGL primitive 的差异。
- 不改变已有 triangle 渲染路径，降低对前 60 个阶段的影响。
- 测试可以直接检查 line buffer 的顶点数量，不需要启动窗口。
- 后续加入 point、polyline、cell array 时，可以沿着同样思路扩展。

## 做了哪些简化

Stage 61 暂时不实现：

```text
线宽状态
线段颜色数组
polyline
cell array
现代 OpenGL 的 glDrawArrays(GL_LINES)
线段拾取
```

当前只实现：

```text
AddLine 保存的二点线段
线段顶点缓冲
固定管线 GL_LINES 绘制
线段顶点数量测试
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage61.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkOpenGLPolyDataMapper.h
Demo/main.cpp
```

这一阶段的重点是理解：mapper 不是直接“显示 PolyData”，而是把 PolyData 中不同类型的 cell 翻译成 OpenGL 能消费的顶点序列。
