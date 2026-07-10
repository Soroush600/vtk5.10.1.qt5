# Stage 29 设计说明：Camera Matrix

## 目标

Stage 29 把相机矩阵显式放进 `vtkCamera`：

```text
GetViewMatrix()
GetProjectionMatrix(aspect)
GetCompositeProjectionMatrix(aspect)
```

并让 `vtkOpenGLPolyDataMapper` 把组合矩阵写入 shader uniform：

```text
modelViewProjectionMatrix
```

## 为什么需要这个阶段

前面阶段中，窗口显示仍然依赖：

```text
gluLookAt
gluPerspective
glOrtho
```

这些调用会在 OpenGL 固定管线内部维护矩阵。对于现代 OpenGL 和 shader 来说，矩阵通常应该由应用侧构造，然后作为 uniform 传入 shader。

Stage 29 的目标就是把这件事显式化：

```text
Camera 状态
  -> ViewMatrix
  -> ProjectionMatrix
  -> CompositeProjectionMatrix
  -> Shader uniform
```

## 主要设计

### View Matrix

`GetViewMatrix()` 根据：

```text
Position
FocalPoint
ViewUp
```

计算相机坐标系：

```text
forward
side
up
```

然后生成类似 `gluLookAt` 的 view matrix。

### Projection Matrix

`GetProjectionMatrix(aspect)` 支持两种模式：

```text
透视投影：根据 ViewAngle、aspect、near/far 构造 perspective matrix
平行投影：根据 ParallelScale、aspect、near/far 构造 orthographic matrix
```

### Composite Projection Matrix

`GetCompositeProjectionMatrix(aspect)` 返回：

```text
ProjectionMatrix * ViewMatrix
```

当前还没有单独的 model matrix uniform，所以命名为 `modelViewProjectionMatrix` 时，model 部分暂时等价于 identity。

### Shader Matrix Uniform

`vtkShaderProgram` 新增矩阵 uniform：

```text
SetMatrixUniform()
HasMatrixUniform()
GetMatrixUniform()
```

`vtkOpenGLPolyDataMapper` 新增：

```text
SetCamera(vtkCamera*)
```

渲染准备时把 camera 的 composite matrix 写入：

```text
modelViewProjectionMatrix
```

## 这样设计的好处

- 相机矩阵从 OpenGL 固定管线中显式暴露出来。
- shader program 开始具备接收矩阵 uniform 的能力。
- 为后续真正替换 `gluLookAt/gluPerspective` 做准备。
- 可以用测试验证矩阵数值，而不是依赖窗口肉眼观察。
- 更接近真实 VTK OpenGL2 后端的相机参数传递方式。

## 做了哪些简化

Stage 29 暂时不实现：

```text
model matrix uniform
normal matrix
窗口真实 aspect 传入 mapper
完全移除 GLU
矩阵 inverse
多 renderer 矩阵管理
```

当前只实现：

```text
ViewMatrix
ProjectionMatrix
CompositeProjectionMatrix
Shader matrix uniform
mapper 接收一个 camera 指针
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage29.cpp
```

它验证：

```text
ViewMatrix 会把相机位置变换到原点
ProjectionMatrix 有合理的透视参数
CompositeProjectionMatrix 能把焦点投影到裁剪范围内
mapper 会把矩阵写入 shader uniform
```

再看源码：

```text
MiniVTK/vtkCamera.h
MiniVTK/vtkMatrix4x4.h
MiniVTK/vtkShaderProgram.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

最重要的调用链是：

```text
mapper.Render(property)
  -> ApplyCameraUniforms()
  -> camera.GetCompositeProjectionMatrix(1.0)
  -> shader.SetMatrixUniform("modelViewProjectionMatrix", matrix)
```
