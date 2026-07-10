# Stage 102 设计说明：Texture Mapping

## 目标

Stage 102 在 `vtkTextureObject` 的基础上，加入最小纹理映射通路。

这个阶段不追求真正把纹理画到窗口上，而是先把 VTK 风格的对象关系建立起来：

```text
vtkPolyData -> vtkPointData -> TCoords
vtkOpenGLPolyDataMapper -> vtkTextureObject
mapper 展开三角形顶点时同步展开 tcoordMC
VAO 暴露 tcoordMC attribute
shader 暴露 textureEnabled uniform
```

这样后续阶段再接 shader sampler、uniform manager 和真实纹理采样时，不需要重新设计数据入口。

## 为什么这样设计

VTK 的纹理映射不是由 mapper 临时保存一份二维坐标，而是数据对象本身携带纹理坐标。典型路径是：

```text
vtkPolyData
  -> vtkPointData
    -> TCoords
```

mapper 的职责是把输入数据展开成适合 OpenGL 使用的 buffer：

```text
point id -> vertexMC
point normal -> normalMC
point scalar -> scalarColor
point tcoord -> tcoordMC
```

所以本阶段把 `TCoords` 放进 `vtkDataSetAttributes`，让 `vtkPointData` 天然获得纹理坐标槽位。`vtkOpenGLPolyDataMapper` 只在构建 buffer 时读取它。

## 主要接口

新增或扩展的接口：

```text
vtkFloatArray::InsertNextTuple2(u, v)
vtkDataSetAttributes::SetTCoords(array)
vtkDataSetAttributes::GetTCoords()
vtkOpenGLPolyDataMapper::SetTexture(texture)
vtkOpenGLPolyDataMapper::GetTexture()
vtkOpenGLPolyDataMapper::GetTexCoordBuffer()
```

`vtkOpenGLPolyDataMapper::BuildBufferObjects()` 会在满足以下条件时构建 texture coordinate buffer：

```text
mapper 设置了 texture
输入 polydata 存在 point tcoords
tcoords 至少有两个分量
tcoords tuple 数量覆盖所有 point
```

如果 texture 被清空，mapper 会释放 `TexCoordBuffer`，并把 shader 中的 `textureEnabled` uniform 设为 0。

## 目前没有做什么

本阶段仍然不做真实纹理采样：

```text
不调用 glTexCoord
不绑定 texture unit
不设置 sampler2D uniform
不改 fragment shader 输出颜色
不处理 repeat / clamp / filter 参数
```

这样做的好处是源码仍然很小，重点清楚：先理解“纹理坐标如何从数据对象进入 mapper 后端”。

## 测试方法

测试构造一个三角形：

```text
三个 point
一个 triangle cell
三个二维 tcoords
一个 2x2 RGBA texture object
```

然后验证：

```text
mapper 能保存 texture 指针
三角形展开后生成 3 个纹理坐标 tuple
纹理坐标 buffer 是 2 分量
buffer 中的 u/v 顺序和 point tcoords 一致
VAO 中出现 tcoordMC attribute
shader 中出现 textureEnabled uniform
取消 texture 后释放 texture coordinate buffer
```

## 和真实 VTK 的对应关系

这个阶段对应真实 VTK 中几个概念的缩小版：

```text
vtkDataSetAttributes::TCoords
vtkTextureObject
vtkOpenGLPolyDataMapper 的 VBO 构建
shader attribute tcoordMC
```

这一阶段的关键不是显示效果，而是建立 VTK 风格的封装层次：数据属性归数据对象，GPU 展开归 mapper，纹理资源归 texture object。
