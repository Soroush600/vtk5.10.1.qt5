# Stage 109 设计说明：Depth Texture

## 目标

Stage 109 在离屏渲染目标基础上加入深度纹理附件。

这一阶段新增的核心能力是：

```text
vtkTextureObject 支持单分量 depth texture
vtkOpenGLFramebufferObject 支持 AttachDepthTexture()
vtkOffscreenRenderTarget 支持 AllocateDepthTexture()
vtkOffscreenRenderTarget 支持 ReadDepthImage()
深度结果用 vtkImageBuffer 的 1 分量图像表达
```

本阶段仍然不调用真实深度缓冲 OpenGL API。深度纹理内容用教学默认值 `255` 表示远平面，重点是建立资源关系和读回路径。

## 为什么这样设计

深度信息是后续多个功能的基础：

```text
拾取
selection pass
遮挡判断
depth peeling
后处理
调试深度图
```

如果 FBO 只能保存颜色附件，离屏渲染只能得到“图像颜色”，无法解释 VTK/OpenGL 后端为什么还要管理 depth attachment。Stage 109 把 depth texture 作为独立资源接入。

## 主要接口

```text
vtkTextureObject::CreateDepthTexture(width, height, depthValues)
vtkOpenGLFramebufferObject::AttachDepthTexture(texture)
vtkOpenGLFramebufferObject::HasDepthTexture()
vtkOpenGLFramebufferObject::GetDepthTexture()
vtkOffscreenRenderTarget::AllocateDepthTexture()
vtkOffscreenRenderTarget::HasDepthTexture()
vtkOffscreenRenderTarget::GetDepthTexture()
vtkOffscreenRenderTarget::ReadDepthImage(image)
```

`CreateDepthTexture()` 使用 `vtkTextureObject::DepthTexture2D` target，并保存 1 分量像素数据。

`ReadDepthImage()` 把 depth texture 的调试像素副本复制到 `vtkImageBuffer`，图像分量数为 1。

## 目前没有做什么

```text
不调用真实 glFramebufferTexture2D
不调用真实 glReadPixels(GL_DEPTH_COMPONENT)
不使用 float 深度
不做非线性深度到世界距离转换
不处理 depth compare sampler
不做 stencil attachment
```

这些内容会在后续阶段逐步补齐：

```text
stage110  selection pass
stage114  depth peeling
stage192  regression image test
```

## 测试方法

测试覆盖：

```text
color-only target 没有 depth texture
AllocateDepthTexture() 会创建匹配尺寸的 depth texture
FBO 能记录 depth texture attachment
带 color + depth texture 的 FBO 仍然 complete
ReadDepthImage() 会生成 1 分量深度图像
默认深度值为 255
ReleaseGraphicsResources() 会释放 depth texture
未分配 target 不能创建或读取 depth texture
```

## 和真实 VTK 的对应关系

真实 VTK/OpenGL 后端中，depth attachment 既可以是 renderbuffer，也可以是 texture。Stage 109 选择 depth texture，是因为它更适合后续读回、选择和多 pass：

```text
offscreen target -> FBO -> depth texture -> depth image
```

这个阶段的价值是让“深度”成为一等资源，而不是隐藏在窗口默认 depth buffer 里的状态。
