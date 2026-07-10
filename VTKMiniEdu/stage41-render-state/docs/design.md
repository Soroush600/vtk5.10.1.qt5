# Stage 41 设计说明：Render State

## 目标

Stage 41 引入一个极简的渲染状态对象：

```text
vtkRenderState
```

它保存一次渲染过程中会被多个对象共同读取的上下文：

```text
vtkRenderer
vtkCamera
window width / height
aspect ratio
frame id
```

## 为什么需要这个阶段

前面阶段的渲染调用大多直接从 `vtkRenderer`、`vtkCamera` 或 `vtkRenderWindow` 读取状态。这样能跑起来，但当渲染流程继续拆细以后，会出现几个问题：

```text
render pass 需要知道当前 renderer 和 camera
坐标转换需要知道 viewport/window size
GPU 缓存需要知道当前 frame id
后续 picker ray 需要使用同一套 camera/window 状态
```

真实 VTK 中有更完整的渲染状态、viewport、pass 和 OpenGL state 协作关系。Stage 41 不追求完整复刻，只先把“当前帧上下文”这个概念单独提炼出来。

## 主要设计

### `vtkRenderState`

新增文件：

```text
MiniVTK/vtkRenderState.h
```

当前只保存非拥有关系：

```text
vtkRenderer*
vtkCamera*
```

也保存几个值类型状态：

```text
WindowWidth
WindowHeight
FrameId
```

`GetAspectRatio()` 由 width/height 计算得到。`SetWindowSize()` 会把小于等于 0 的输入收敛为 1，避免除零。

### `vtkRenderer` 中的状态挂点

`vtkRenderer` 增加：

```text
GetLastRenderState()
```

每次 `Render()` 时更新：

```text
Renderer = this
Camera = ActiveCamera
FrameId = FrameCounter
```

当前还没有把窗口大小从 `vtkRenderWindow` 传进 renderer，所以 `LastRenderState` 里的 window size 保持默认值。测试会直接构造 `vtkRenderState` 验证窗口尺寸和 aspect ratio 行为。后续 stage 再把 render window、viewport、坐标转换接进来。

## 这样设计的好处

- 把“当前帧上下文”从具体渲染函数参数中独立出来。
- 后续 `vtkRenderPass` 可以接收状态对象，而不是继续从 renderer 到处查询。
- 坐标转换、拾取射线和 debug 记录可以共享同一份 frame id、camera、window size。
- `vtkRenderState` 不拥有 renderer/camera，避免在教学版里过早引入复杂生命周期。
- 代码量很小，便于理解 VTK 如何逐步把渲染流程拆成对象协作。

## 做了哪些简化

Stage 41 暂时不实现：

```text
多 viewport
normalized viewport 坐标
OpenGL framebuffer 状态
渲染 pass 专用状态栈
窗口 resize 自动传递
双缓冲/多采样状态
```

当前只实现：

```text
renderer/camera 指针
window width/height
aspect ratio
frame id
renderer 每帧更新 LastRenderState
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage41.cpp
```

它验证：

```text
vtkRenderState 保存当前 renderer
vtkRenderState 保存当前 camera
vtkRenderState 保存窗口尺寸
vtkRenderState 计算 aspect ratio
vtkRenderState 保存 frame id
```

再看源码：

```text
MiniVTK/vtkRenderState.h
MiniVTK/vtkRenderer.h
```

最重要的变化是 `vtkRenderer::Render()` 在真正渲染 actor 前，先刷新当前帧状态：

```text
Render()
  update LastRenderState
  ApplyLights()
  RenderPass or RenderActors()
```
