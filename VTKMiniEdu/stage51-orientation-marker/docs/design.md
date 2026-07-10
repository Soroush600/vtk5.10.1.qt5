# Stage 51 设计说明：Orientation Marker

## 目标

Stage 51 新增一个方向标记 widget：

```text
vtkOrientationMarkerWidget
```

它保存一个 marker actor，例如 `vtkAxesActor`，并用归一化 viewport 指定它应该显示在窗口的哪个角落。

## 为什么需要这个阶段

Stage 50 已经有了轻量 `vtkAxesActor`，但它只是一个方向对象。真实 VTK 中，orientation marker 会把 axes 放到渲染窗口角落，用于提示当前相机方向。

Stage 51 先实现布局和状态：

```text
marker actor
enabled
normalized viewport
pixel viewport
```

实际 OpenGL overlay 绘制留给后续 render pass 扩展。

## 主要设计

### `vtkOrientationMarkerWidget`

新增文件：

```text
MiniVTK/vtkOrientationMarkerWidget.h
```

核心接口：

```text
SetOrientationMarker()
GetOrientationMarker()
SetEnabled()
GetEnabled()
SetViewport()
GetViewportPixels()
```

### viewport 表达

`SetViewport()` 接收 0..1 的归一化坐标：

```text
xmin, ymin, xmax, ymax
```

`GetViewportPixels(width, height)` 把它换算成像素矩形：

```text
XMin = xmin * width
YMin = ymin * height
XMax = xmax * width
YMax = ymax * height
```

输入会被 clamp 到 0..1，避免 marker 越出窗口。

## 这样设计的好处

- 把方向标记的“内容”和“屏幕位置”分开。
- 使用 normalized viewport，窗口大小改变时 marker 仍然停留在相对角落。
- 为后续 overlay pass 提供清晰的像素 viewport。
- 不急着引入第二个 renderer，保持代码小而可读。

## 做了哪些简化

Stage 51 暂时不实现：

```text
真实 overlay 渲染
独立 marker renderer
marker 与主相机同步
交互式拖动 marker 位置
边框显示
```

当前只实现：

```text
保存 vtkAxesActor 指针
enabled 开关
归一化 viewport
像素 viewport 换算
viewport clamp
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage51.cpp
```

它验证：

```text
marker widget 保存 axes actor
enabled 状态可读写
normalized viewport 能换算成像素矩形
越界 viewport 会被 clamp
```

再看源码：

```text
MiniVTK/vtkOrientationMarkerWidget.h
MiniVTK/vtkAxesActor.h
```

这一阶段的重点是理解 VTK overlay 类组件通常会先定义布局区域，再由渲染 pass 或子 renderer 负责画出来。
