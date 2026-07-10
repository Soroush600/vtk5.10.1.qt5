# Stage 104 设计说明：Uniform Manager

## 目标

Stage 104 新增 `vtkUniformManager`，把 shader uniform 的保存和应用从 mapper 中分离出来。

这一阶段新增的核心能力是：

```text
保存 vec3 uniform
保存 scalar uniform
保存 matrix uniform
统一 ApplyToShader()
mapper 通过 uniform manager 设置 diffuseColor、light、camera matrix、textureEnabled
```

这样后续增加 sampler、FBO、selection pass 或调试 uniform 时，不需要继续把 `Shader.SetUniform()` 调用散落在 mapper 各处。

## 为什么这样设计

前几个阶段中，mapper 已经直接设置了多类 shader uniform：

```text
diffuseColor
lightDirection
lightColor
modelViewProjectionMatrix
textureEnabled
```

如果继续直接调用 `vtkShaderProgram::SetUniform()`，mapper 会逐渐承担太多职责：

```text
决定要设置哪些 uniform
保存 uniform 当前值
把值应用到 shader
判断调试时有哪些 uniform 可见
```

Stage 104 把“保存和应用 uniform”拆给 `vtkUniformManager`，mapper 只负责收集当前帧需要的值。

## 主要接口

```text
vtkUniformManager::SetUniform1f(name, x)
vtkUniformManager::SetUniform3f(name, x, y, z)
vtkUniformManager::SetMatrix4x4(name, matrix)
vtkUniformManager::HasUniform(name)
vtkUniformManager::GetNumberOfUniforms()
vtkUniformManager::ApplyToShader(shader)
vtkOpenGLPolyDataMapper::GetUniformManager()
```

`SetUniform1f()` 在教学版中复用 `vtkShaderProgram` 现有 vec3 uniform 存储，把 scalar 放在 x 分量中。这不是完整 GLSL 类型系统，只是为了让 scalar uniform 有一个轻量可测试的表达。

## Mapper 中的变化

`vtkOpenGLPolyDataMapper::PrepareModernResources()` 的 uniform 流程变成：

```text
Uniforms.Clear()
根据 property 写 diffuseColor
根据 light 写 lightDirection / lightColor
根据 camera 写 modelViewProjectionMatrix
根据 texture/tcoords 写 textureEnabled
Uniforms.ApplyToShader(&Shader)
```

`BindVertexArray()` 仍然会更新 textureEnabled，因为它最清楚当前 `TexCoordBuffer` 是否有效。这个阶段保留这种小重复，避免为了一个 uniform 引入更复杂的渲染状态对象。

## 目前没有做什么

本阶段不做完整 uniform 类型系统：

```text
不区分 int、float、vec2、vec3、vec4、mat4 的完整 GLSL 类型
不处理 sampler2D 的 texture unit
不做 uniform location 缓存
不做 OpenGL glUniform 调用
不做 shader program 之间的 uniform 继承
```

这些内容会在后续阶段逐步引入，尤其是 texture sampler 和 shader cache。

## 测试方法

测试覆盖：

```text
vtkUniformManager 能保存 3 个 uniform
能识别 vec3、scalar、matrix uniform
ApplyToShader() 能把值写入 vtkShaderProgram
mapper 能把 property color 写入 diffuseColor
mapper 能把 camera matrix 写入 modelViewProjectionMatrix
stage103 的 shader replacement 和已有 mapper 流程不被破坏
```

## 和真实 VTK 的对应关系

真实 VTK 的 OpenGL 后端会围绕 shader program 管理大量 uniform，例如矩阵、材质、灯光、纹理、裁剪平面和选择 id。Stage 104 只保留最小思想：

```text
mapper 决定当前渲染状态
uniform manager 保存状态对应的 shader 参数
shader program 负责最终接收参数
```

这个分层可以让后续 OpenGL 封装继续扩展，而不让 mapper 变成所有 shader 参数的杂物间。
