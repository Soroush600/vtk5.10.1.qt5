# Stage 107 设计说明：Offscreen Render

## 目标

Stage 107 新增 `vtkOffscreenRenderTarget`，把 `vtkTextureObject` 和 `vtkOpenGLFramebufferObject` 组合成一个最小离屏渲染目标。

这一阶段新增的核心能力是：

```text
按宽高分配 color texture
把 color texture 附加到 FBO
BeginRender() 绑定 FBO
EndRender() 解绑 FBO
记录是否处于 rendering 状态
记录离屏 frame id
统一释放 texture 和 FBO
```

本阶段仍然不真正绘制像素。它先建立“离屏渲染一帧”的对象生命周期，为后续 render-to-image 和 depth texture 做准备。

## 为什么这样设计

离屏渲染不是一个单独的 OpenGL 调用，而是一组资源和状态的组合：

```text
color texture
framebuffer object
绑定目标
渲染开始
渲染结束
资源释放
```

如果把这些逻辑散落在 render window 或 mapper 中，后续会很难解释 VTK 如何封装 offscreen rendering。Stage 107 把它收束成 `vtkOffscreenRenderTarget`。

## 主要接口

```text
vtkOffscreenRenderTarget::Allocate(width, height)
vtkOffscreenRenderTarget::BeginRender()
vtkOffscreenRenderTarget::EndRender()
vtkOffscreenRenderTarget::ReleaseGraphicsResources()
vtkOffscreenRenderTarget::IsAllocated()
vtkOffscreenRenderTarget::IsRendering()
vtkOffscreenRenderTarget::GetColorTexture()
vtkOffscreenRenderTarget::GetFramebufferObject()
vtkOffscreenRenderTarget::GetFrameId()
```

`Allocate()` 会创建一张 RGBA color texture，并把它附加到 FBO。

`BeginRender()` 要求 target 已分配且 FBO 完整。成功后会绑定 FBO，并递增 frame id。

`EndRender()` 负责解绑 FBO，清除 rendering 状态。

## 目前没有做什么

```text
不创建真实 OpenGL 离屏 context
不执行 renderer.Render()
不调用 glViewport / glClear
不读回像素
不保存 depth texture
不和窗口前台 framebuffer 切换
```

这些内容会在后续阶段逐步补齐：

```text
stage108  render to image
stage109  depth texture
stage110  selection pass
```

## 测试方法

测试覆盖：

```text
新建 target 未分配、未渲染
合法宽高可以分配 color texture 和完整 FBO
BeginRender() 会绑定 FBO、进入 rendering 状态并递增 frame id
EndRender() 会解绑 FBO、退出 rendering 状态
ReleaseGraphicsResources() 会释放 texture 和 FBO
非法宽高分配失败
未分配 target 不能 BeginRender()
```

## 和真实 VTK 的对应关系

真实 VTK 的离屏渲染要处理窗口系统、OpenGL context、FBO、viewport、像素读回和 render pass。Stage 107 只保留最小对象关系：

```text
离屏目标拥有 color texture
离屏目标拥有 FBO
BeginRender / EndRender 管理目标绑定
资源释放由离屏目标集中负责
```

这个阶段的价值是把“离屏渲染”从抽象概念落到一个可测试的资源生命周期。
