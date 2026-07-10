# Stage 106 设计说明：Framebuffer Object

## 目标

Stage 106 新增 `vtkOpenGLFramebufferObject`，封装教学版 framebuffer object。

这一阶段新增的核心能力是：

```text
创建教学版 FBO 句柄
附加 color texture
附加 depth buffer 标记
维护 framebuffer 宽高
判断 framebuffer 是否 complete
Bind / UnBind 绑定状态
ReleaseGraphicsResources 释放资源
```

本阶段仍然不调用真实 `glGenFramebuffers` / `glFramebufferTexture2D`，重点是提炼 VTK OpenGL 后端中 FBO 资源对象的边界。

## 为什么这样设计

Framebuffer object 是 OpenGL 深化路线的关键资源。后续很多功能都依赖它：

```text
离屏渲染
render to image
depth texture
selection pass
透明渲染多 pass
后处理
```

如果直接在 render window 或 mapper 里保存 FBO 字段，后续会很难管理附件、绑定状态和释放路径。Stage 106 先把 FBO 独立成对象，让后续阶段可以围绕它继续扩展。

## 主要接口

```text
vtkOpenGLFramebufferObject::AttachColorTexture(texture)
vtkOpenGLFramebufferObject::AttachDepthBuffer(width, height)
vtkOpenGLFramebufferObject::Bind()
vtkOpenGLFramebufferObject::UnBind()
vtkOpenGLFramebufferObject::ReleaseGraphicsResources()
vtkOpenGLFramebufferObject::IsCreated()
vtkOpenGLFramebufferObject::IsBound()
vtkOpenGLFramebufferObject::IsComplete()
vtkOpenGLFramebufferObject::GetColorTexture()
vtkOpenGLFramebufferObject::GetWidth()
vtkOpenGLFramebufferObject::GetHeight()
vtkOpenGLFramebufferObject::HasDepthBuffer()
```

`AttachColorTexture()` 会从 `vtkTextureObject` 读取宽高，并创建非零教学句柄。

`AttachDepthBuffer()` 只记录深度附件尺寸和存在标记。`IsComplete()` 要求：

```text
必须有 color texture
如果有 depth buffer，depth 尺寸必须和 color texture 尺寸一致
```

## 目前没有做什么

```text
不调用真实 FBO OpenGL API
不支持多个 color attachment
不支持 depth texture
不支持 stencil attachment
不检查 OpenGL framebuffer status
不和 render window 的默认 framebuffer 切换
```

这些内容会在后续阶段逐步补齐：

```text
stage107  offscreen render
stage108  render to image
stage109  depth texture
stage110  selection pass
```

## 测试方法

测试覆盖：

```text
新建 FBO 没有句柄、未绑定、不完整
附加有效 color texture 后创建句柄
FBO 尺寸跟随 color texture
有 color texture 时 complete
附加匹配尺寸 depth buffer 后仍 complete
Bind / UnBind 改变绑定状态
ReleaseGraphicsResources 清理句柄、附件和状态
空 color texture 会被拒绝
depth-only FBO 在教学版中不完整
```

## 和真实 VTK 的对应关系

真实 VTK OpenGL 后端会用 framebuffer object 支撑离屏渲染、选择、图像输出和多 pass 渲染。Stage 106 对应的是这个对象模型的最小版本：

```text
FBO 是独立 GPU 资源
color/depth attachment 是 FBO 的组成部分
绑定状态和资源释放必须集中管理
完整性检查是使用 FBO 前的必要步骤
```

这个阶段的价值是让后续离屏渲染不再凭空出现，而是建立在一个可测试的 framebuffer 资源对象上。
