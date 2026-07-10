# Stage 69 设计说明：Renderer Viewport

## 目标

Stage 69 给 renderer 加入 viewport：

```text
vtkRenderer::SetViewport(xmin, ymin, xmax, ymax)
vtkRenderer::GetViewport()
```

viewport 使用归一化窗口坐标，范围通常是 `0.0` 到 `1.0`。

## 为什么需要这个阶段

Stage 68 已经支持一个 render window 中保存多个 renderer，并按 layer 排序渲染。

但多个 renderer 如果都占满整个窗口，就只能做覆盖层。真实 VTK 还需要：

```text
左右分屏
四视图
角落方向标
局部小窗口
```

这些都需要 renderer 拥有自己的 viewport。

## 主要设计

`vtkRenderer` 新增：

```text
ViewportXMin / ViewportYMin
ViewportXMax / ViewportYMax
SetViewport()
GetViewport()
```

为了让测试不依赖真实窗口，renderer 还记录最近一次像素 viewport：

```text
SetLastViewportPixels()
GetLastViewportX()
GetLastViewportY()
GetLastViewportWidth()
GetLastViewportHeight()
```

`vtkWin32OpenGLRenderWindow` 在渲染每个 renderer 前，把归一化 viewport 换算成像素：

```text
x      = xmin * windowWidth
y      = ymin * windowHeight
width  = (xmax - xmin) * windowWidth
height = (ymax - ymin) * windowHeight
```

然后调用：

```text
glViewport(x, y, width, height)
```

## 这样设计的好处

- renderer 的 viewport 与窗口实际像素尺寸解耦。
- 多 renderer 可以共享一个 render window，却绘制到不同区域。
- 测试可以直接验证归一化坐标到像素坐标的转换。
- 为 stage70 的 multiple renderers 场景做准备。

## 做了哪些简化

Stage 69 暂时不实现：

```text
viewport 裁剪
scissor test
每个 viewport 独立清屏
多 renderer 鼠标事件命中分发
背景色混合
```

当前只实现：

```text
Renderer 保存归一化 viewport
RenderWindow 转成像素 viewport
渲染前应用 glViewport
测试用窗口尺寸接口
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage69.cpp
```

再看源码：

```text
MiniVTK/vtkRenderer.h
MiniVTK/vtkRenderWindow.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

这一阶段的重点是理解：viewport 属于 renderer 的屏幕布局状态，而不是相机的世界空间状态。
