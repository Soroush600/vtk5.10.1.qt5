# Stage 70 设计说明：Multiple Renderers

## 目标

Stage 70 把 Stage 68 和 Stage 69 的机制收束到 `vtkMiniViewer`：

```text
主 renderer
overlay renderer
同一个 render window
不同 layer
不同 viewport
```

这是多 renderer 应用结构的最小闭环。

## 为什么需要这个阶段

Stage 68 让 render window 可以按 layer 顺序渲染多个 renderer。Stage 69 让每个 renderer 有自己的 viewport。

但这些机制还只是底层能力。Stage 70 把它们放入 viewer：

```text
主 renderer：负责 3D 场景
overlay renderer：负责右上角 overlay 区域
```

后续方向标、坐标轴、标注和 widget 表示物都可以放入 overlay renderer。

## 主要设计

`vtkMiniViewer` 新增：

```text
vtkRenderer OverlayRenderer
GetOverlayRenderer()
```

构造时配置：

```text
Renderer.SetLayer(0)
Renderer.SetViewport(0.0, 0.0, 1.0, 1.0)

OverlayRenderer.SetLayer(1)
OverlayRenderer.SetViewport(0.75, 0.75, 1.0, 1.0)
```

render window 中加入两个 renderer：

```text
Window->AddRenderer(&Renderer)
Window->AddRenderer(&OverlayRenderer)
```

## 这样设计的好处

- `vtkMiniViewer` 从单 renderer 结构升级为多 renderer 结构。
- overlay renderer 的 layer 高于主 renderer，天然后绘制。
- overlay renderer 使用右上角 viewport，后续可以放 orientation marker。
- 测试可以验证 renderer 数量、layer、viewport 和渲染顺序。

## 做了哪些简化

Stage 70 暂时不实现：

```text
overlay 中的真实 prop
透明背景
清屏策略
overlay interactor 分发
renderer collection
多 renderer picking
```

当前只实现：

```text
MiniViewer 持有两个 renderer
主 renderer 全窗口
overlay renderer 右上角
render window 按 layer 渲染
```

## 与 Stage 61-70 的关系

Stage 61-62 让 `vtkPolyData` 的线和点进入 OpenGL mapper。

Stage 63-67 建立 prop、prop3D、prop collection 和 assembly。

Stage 68-70 把 renderer layer、viewport 和多 renderer viewer 串起来。

这一组阶段的重点是：MiniVTK 开始从“一个 actor 显示一个模型”过渡到“多个可渲染对象由 renderer/window 组织成场景”。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage70.cpp
```

再看源码：

```text
MiniVTK/vtkMiniViewer.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

这一阶段的重点是理解：多 renderer 不是简单多画几次，而是 layer、viewport、窗口和 viewer 共同组织出来的应用结构。
