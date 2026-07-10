# Stage 117 设计说明：GPU Resource Lifecycle

## 目标

Stage 117 扩展 `vtkGPUResourceManager`，让它不再只管理 VBO，而是能统一登记和释放常见 OpenGL 后端资源。

这一阶段纳入管理的资源包括：

```text
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
vtkTextureObject
vtkShaderCache
vtkOpenGLFramebufferObject
```

新增的核心能力是：

```text
登记 buffer / VAO / texture / shader cache / FBO
统计每类已登记资源数量
统计全部已登记资源数量
ReleaseAll() 统一调用各资源的释放入口
保留原有 buffer build time 和 UploadBufferIfNeeded() 行为
```

## 为什么这样设计

前面阶段已经陆续加入了多个 OpenGL 封装对象：

```text
VBO
VAO
texture
shader program / shader cache
framebuffer object
offscreen render target
```

如果每个类都在自己的角落释放资源，真实项目中很容易出现：

```text
窗口销毁时遗漏释放
mapper 输入变化后旧 GPU 资源仍然残留
FBO 持有已经失效的 texture
shader cache 没有清空
调试时不知道当前有哪些资源被追踪
```

Stage 117 先建立一个统一入口：`vtkGPUResourceManager::ReleaseAll()`。

## 主要接口

```text
vtkGPUResourceManager::RegisterBuffer(name, buffer)
vtkGPUResourceManager::RegisterVertexArray(name, vao)
vtkGPUResourceManager::RegisterTexture(name, texture)
vtkGPUResourceManager::RegisterShaderCache(name, cache)
vtkGPUResourceManager::RegisterFramebuffer(name, framebuffer)

vtkGPUResourceManager::GetNumberOfTrackedBuffers()
vtkGPUResourceManager::GetNumberOfTrackedVertexArrays()
vtkGPUResourceManager::GetNumberOfTrackedTextures()
vtkGPUResourceManager::GetNumberOfTrackedShaderCaches()
vtkGPUResourceManager::GetNumberOfTrackedFramebuffers()
vtkGPUResourceManager::GetNumberOfTrackedResources()

vtkGPUResourceManager::ReleaseAll()
vtkGPUResourceManager::GetReleaseCount()
```

原有接口继续保留：

```text
UploadBufferIfNeeded()
GetResourceBuildTime()
```

## 释放策略

`ReleaseAll()` 当前执行：

```text
buffer          -> Release()
VAO             -> Release()
texture         -> ReleaseGraphicsResources()
shader cache    -> Clear()
FBO             -> ReleaseGraphicsResources()
buffer mtime    -> reset to 0
release count   -> +1
```

这个 stage 不负责销毁对象本身，只调用对象已有的资源释放方法。

## 为什么不在这里做所有权

教学版 manager 保存的是裸指针引用，不负责 `new/delete`。

原因是本阶段只讨论“统一释放 GPU 资源”：

```text
谁拥有 C++ 对象
谁负责引用计数
什么时候对象析构
```

这些问题比 release path 更复杂，放在同一阶段会让源码变厚。后续可以继续演进：

```text
stage118  mapper resource release
stage184  live object report
stage185  render resource report
```

## 和前一阶段的关系

Stage 116 加入 `vtkShaderCache`，解决 shader program 重复创建的问题。

Stage 117 把 shader cache 放入更大的资源生命周期视角中：

```text
shader cache 不是孤立工具
它也需要被统一清空
它和 buffer / texture / FBO 一样属于渲染后端资源
```

## 目前没有做什么

```text
不自动发现 mapper 内部资源
不处理 OpenGL context 丢失
不做引用计数
不做延迟释放队列
不按 renderer / window 分组资源
不输出详细资源报告
```

这些内容会在后续阶段继续拆分。

## 测试方法

测试覆盖：

```text
manager 可以登记 buffer / VAO / texture / shader cache / FBO
每类资源计数正确
总资源计数正确
ReleaseAll() 会释放 buffer 数据
ReleaseAll() 会解绑 VAO
ReleaseAll() 会释放 texture handle
ReleaseAll() 会清空 shader cache
ReleaseAll() 会释放 FBO handle
ReleaseAll() 会增加 release count
stage116 的 shader cache 测试继续保留
```

## 学习价值

这一阶段的重点是理解 VTK OpenGL 后端为什么需要资源管理层。

可以重点观察：

```text
OpenGL 对象生命周期通常长于一次 Render()
多个封装对象有不同的释放函数
窗口或 mapper 释放时需要统一入口
资源追踪数量本身就是调试信息
```

后续阅读真实 VTK 时，可以把这个阶段当作缩小模型，对照理解 mapper、render window、resource manager 如何协同释放 GPU 资源。
