# Stage 72 设计说明：Polyline Cell

## 目标

Stage 72 在 `vtkPolyData` 中加入 polyline cell：

```text
AddPolyline(numberOfIds, ids)
GetPolylines()
GetNumberOfPolylines()
```

polyline 使用 Stage 71 新增的 `vtkCellArray` 保存多个 point id。

## 为什么需要这个阶段

Stage 61 的 line cell 只能表达两个点组成的一条线段。真实 VTK 中还需要 polyline：

```text
p0 -> p1 -> p2 -> p3
```

它是一个 cell，但渲染时会变成多条连续线段：

```text
p0-p1
p1-p2
p2-p3
```

这正好展示 `vtkCellArray` 处理可变长度 cell 的价值。

## 主要设计

`vtkPolyData` 新增：

```text
vtkCellArray PolylineCells
AddPolyline()
GetPolylines()
GetNumberOfPolylines()
```

`vtkOpenGLPolyDataMapper` 在构建 line buffer 时追加 polyline 展开：

```text
N 个点的 polyline -> N-1 条 GL_LINES 线段
```

固定管线 `Render()` 也执行同样展开，保证测试路径和真实窗口路径一致。

## 这样设计的好处

- 让 `vtkCellArray` 不再只是 line 的包装，而能表达变长 cell。
- 保持 OpenGL 绘制路径简单，仍然使用已有 `LineVertexBuffer`。
- 学习者可以看到“数据模型中的一个 cell”和“渲染后多个 primitive”的区别。
- 为后续 polygon cell、cell type 统一表示做准备。

## 做了哪些简化

Stage 72 暂时不实现：

```text
polyline 专用 cell type
polyline 拾取
polyline 标量颜色
断线 strip
用 glDrawArrays 渲染
```

当前只实现：

```text
polyline cell array
按相邻点展开为线段
line vertex buffer 复用
固定管线 GL_LINES 绘制
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage72.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkCellArray.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

这一阶段的重点是理解：polyline 在数据层是一个 cell，在 OpenGL 层会被拆成多段线段。
