# Stage 101 设计说明：Texture Object

## 目标

Stage 101 是 101-120 OpenGL 深化路线的第一步。

这个阶段新增 `vtkTextureObject`，用来表达 VTK OpenGL 后端中“纹理资源对象”的最小形态：

```text
OpenGL texture id
texture target
width / height / components
CPU 侧上传数据副本
上传时间戳
资源释放入口
```

这一阶段暂时不直接调用真实 `glTexImage2D`。原因是教学目标不是一次性完成纹理渲染，而是先把 VTK 封装 OpenGL 资源的对象边界提炼出来。

## 为什么先做 TextureObject

前面的 OpenGL 资源主要是 buffer、VAO、shader：

```text
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
vtkShaderProgram
```

纹理是另一类典型 GPU 资源。它和 buffer 一样需要上传、缓存和释放，但它还有自己的特点：

```text
有 target，例如 2D texture
有宽高和像素格式
通常由 mapper 或 actor property 引用
会参与 shader sampler uniform
可能被 framebuffer 或 selection pass 复用
```

所以 Stage 101 只做资源对象本身，为后续 `stage102-texture-mapping` 铺路。

## 主要接口

```text
vtkTextureObject::Create2DFromRGBA(width, height, pixels)
vtkTextureObject::ReleaseGraphicsResources()
vtkTextureObject::IsCreated()
vtkTextureObject::GetHandle()
vtkTextureObject::GetTarget()
vtkTextureObject::GetWidth()
vtkTextureObject::GetHeight()
vtkTextureObject::GetComponents()
vtkTextureObject::GetUploadMTime()
vtkTextureObject::GetUploadedPixelsForDebug()
```

`Create2DFromRGBA()` 接收最简单的 RGBA 像素数据。调用成功后，texture object 会保存：

```text
一个非零教学句柄
Texture2D target
宽度、高度、分量数
上传时间戳
CPU 侧调试数据副本
```

`ReleaseGraphicsResources()` 会清空句柄、尺寸和调试像素数据。这个名字沿用 VTK 风格，强调 GPU 资源释放通常不是普通析构逻辑的一部分，而是和 render window / OpenGL context 生命周期相关。

## 为什么不直接调用 OpenGL

真实 VTK 的纹理对象需要处理：

```text
OpenGL context 是否存在
纹理 id 的 glGenTextures / glDeleteTextures
内部格式和外部格式
采样参数
active texture unit
和 shader sampler uniform 的绑定
```

如果 Stage 101 一次性引入这些内容，源码会立刻变大，不利于观察“资源对象边界”。因此本阶段用教学句柄模拟 OpenGL id，把重点放在对象职责上。

后续阶段可以逐步补充：

```text
stage102  让 mapper 使用纹理坐标和 sampler
stage104  通过 uniform manager 绑定 sampler uniform
stage106  让 framebuffer 使用 texture attachment
stage117  统一整理 GPU 资源生命周期
```

## 测试方法

测试覆盖以下行为：

```text
新建 texture 没有句柄
合法 RGBA 像素可以创建 2D texture
创建后保存尺寸、target、分量数和上传时间
调试像素副本保留上传数据
释放后句柄和尺寸被清空
非法尺寸或空像素不会创建 texture
stage100 已有的 pipeline graph 和 mini application 行为继续保留
```

这个测试保证 Stage 101 新增的是一个独立、可观察、可释放的 OpenGL 资源对象，而不是只在 mapper 内部临时保存几个字段。
