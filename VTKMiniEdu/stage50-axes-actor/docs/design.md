# Stage 50 设计说明：Axes Actor

## 目标

Stage 50 新增一个轻量坐标轴 actor：

```text
vtkAxesActor
```

它保存 X/Y/Z 三条轴线的长度、起点、终点和标签。

## 为什么需要这个阶段

三维查看器通常需要一个坐标方向提示。真实 VTK 中 `vtkAxesActor` 会生成几何、文字标签和可渲染表示，常和 orientation marker 一起使用。

当前 MiniVTK 的 `vtkPolyData` 还只有点和三角，没有线段 cell。为了不把 stage50 变成 polydata cell 类型扩展，本阶段只实现 axes actor 的数据模型：

```text
X axis: origin -> +X
Y axis: origin -> +Y
Z axis: origin -> +Z
```

实际渲染表现留给后续阶段。

## 主要设计

### `vtkAxesActor`

新增文件：

```text
MiniVTK/vtkAxesActor.h
```

核心接口：

```text
SetTotalLength(x, y, z)
GetNumberOfAxes()
GetAxisStartPoint(index)
GetAxisEndPoint(index)
GetAxisLabel(index)
```

默认三条轴长度都是 1。

### 轴线约定

三条轴从原点出发：

```text
X: (0,0,0) -> (XLength,0,0)
Y: (0,0,0) -> (0,YLength,0)
Z: (0,0,0) -> (0,0,ZLength)
```

标签固定为：

```text
X / Y / Z
```

## 这样设计的好处

- 为 orientation marker 提供可复用的方向对象。
- 不急着扩展 polydata 线段，保持每个 stage 的学习点单一。
- 轴线端点是显式数据，容易测试和阅读。
- 后续可以把这个 actor 连接到 overlay pass 或专用 mapper。

## 做了哪些简化

Stage 50 暂时不实现：

```text
线段 cell
箭头圆锥
文字标签渲染
颜色属性
OpenGL 绘制
屏幕角落 overlay
```

当前只实现：

```text
三条轴的长度
三条轴的起点/终点
X/Y/Z 标签
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage50.cpp
```

它验证：

```text
axes actor 有三条轴
SetTotalLength() 控制三条轴终点
标签为 X/Y/Z
```

再看源码：

```text
MiniVTK/vtkAxesActor.h
```

这一阶段的重点是理解辅助 actor 的数据表达，为下一阶段 orientation marker 做准备。
