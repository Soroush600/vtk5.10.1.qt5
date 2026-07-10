# Stage 119 设计说明：OpenGL Backend Summary

## 目标

Stage 119 新增 `vtkOpenGLBackendSummary`，用一个可测试的总结类梳理 MiniVTK OpenGL 后端对象之间的职责和关系。

这一阶段新增的核心能力是：

```text
列出 OpenGL 后端核心对象
列出对象之间的依赖关系
判断某个对象是否在总结中
判断某个对象关系是否存在
生成中文总结文本
```

## 为什么这样设计

Stage 101 到 Stage 118 已经陆续加入：

```text
texture
shader replacement
uniform manager
OpenGL error checker
FBO
offscreen render target
image/depth readback
selection pass
translucent pass
blend state
depth peeling lite
render pass categories
shader cache
GPU resource lifecycle
mapper resource release
```

这些对象如果单独看都不大，但放在一起后，读源码的人需要一张“关系图”。

Stage 119 不再新增渲染效果，而是把这些对象整理成一个源码内的总结模型。

## 主要接口

```text
vtkOpenGLBackendSummary::GetNumberOfObjects()
vtkOpenGLBackendSummary::GetNumberOfRelations()
vtkOpenGLBackendSummary::HasObject(name)
vtkOpenGLBackendSummary::HasRelation(from, to)
vtkOpenGLBackendSummary::BuildText()
```

`BuildText()` 输出中文文本，包含：

```text
对象列表
对象职责
关系列表
关系说明
```

## 当前总结的核心对象

```text
vtkOpenGLPolyDataMapper
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
vtkShaderProgram
vtkShaderCache
vtkUniformManager
vtkTextureObject
vtkOpenGLFramebufferObject
vtkOffscreenRenderTarget
vtkGPUResourceManager
vtkOpenGLState
vtkRenderPass
```

## 当前总结的典型关系

```text
vtkOpenGLPolyDataMapper -> vtkOpenGLBufferObject
vtkOpenGLPolyDataMapper -> vtkOpenGLVertexArrayObject
vtkOpenGLPolyDataMapper -> vtkShaderProgram
vtkUniformManager -> vtkShaderProgram
vtkShaderCache -> vtkShaderProgram
vtkTextureObject -> vtkOpenGLFramebufferObject
vtkOffscreenRenderTarget -> vtkOpenGLFramebufferObject
vtkOffscreenRenderTarget -> vtkTextureObject
vtkGPUResourceManager -> vtkOpenGLBufferObject
vtkGPUResourceManager -> vtkOpenGLFramebufferObject
vtkRenderPass -> vtkOpenGLState
```

这些关系不是完整 VTK 的全部关系，而是 MiniVTK 当前阶段最重要的学习路径。

## 和前一阶段的关系

Stage 118 关注 mapper 资源释放：

```text
mapper input changed -> release old VBO / VAO / mapped ids
```

Stage 119 把 mapper 放回整个 OpenGL backend 结构中：

```text
mapper -> buffer / VAO / shader / uniform / state / resource lifecycle
```

这样读者可以从单个类回到整体架构。

## 目前没有做什么

```text
不自动扫描源码
不生成 Graphviz / DOT 文件
不输出 HTML 文档
不分析继承层次
不映射到真实 VTK 源码路径
```

这些会在后续阅读工具阶段继续扩展：

```text
stage181  module layout notes
stage182  class hierarchy dumper
stage195  vtk source map
stage196  opengl source reading guide
```

## 测试方法

测试覆盖：

```text
summary 至少包含核心 OpenGL 后端对象
summary 包含 mapper、buffer、VAO、shader、cache、texture、FBO、resource manager
summary 至少包含核心对象关系
summary 能识别 mapper -> buffer 关系
summary 能识别 mapper -> shader 关系
summary 能识别 offscreen target -> FBO 关系
BuildText() 输出中文标题
BuildText() 输出关系文本
stage118 的 mapper resource release 测试继续保留
```

## 学习价值

这一阶段的重点是把“已经写过的源码”变成“可以回看和对照的架构图”。

阅读建议：

```text
先看 vtkOpenGLBackendSummary.h
再按对象列表跳到对应头文件
最后按关系列表理解调用链和所有权边界
```

如果目标是学习 VTK 5.10.1 对 OpenGL 的封装，这一阶段可以作为后续阅读真实源码前的索引页。
