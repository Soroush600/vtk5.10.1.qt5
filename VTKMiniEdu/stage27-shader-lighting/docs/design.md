# Stage 27 设计说明：Shader Lighting

## 目标

Stage 27 在 Stage 26 的现代 mapper 资源链路上，加入 shader lighting 所需的数据通路：

```text
normal buffer
normalMC attribute
lightDirection uniform
lightColor uniform
```

## 为什么需要这个阶段

前面阶段的 shader 只处理：

```text
vertexMC
diffuseColor
```

这只能表达“顶点位置”和“基础颜色”。如果要在 shader 中做光照，至少还需要：

```text
法线
光照方向
光照颜色
光照强度
```

Stage 27 先把这些数据从 VTK 对象传到 shader program，而不是马上实现完整 GLSL 光照。

## 主要设计

### Normal Buffer

`vtkOpenGLPolyDataMapper` 新增：

```text
NormalBuffer
GetNormalBuffer()
```

`BuildBufferObjects()` 在展开顶点坐标时，同时展开点法线：

```text
VertexBuffer: x y z
NormalBuffer: nx ny nz
```

如果 `vtkPolyData` 中有点法线，就使用点法线；否则仍然使用简化的坐标归一化结果作为默认法线。

### `normalMC` Attribute

`BindVertexArray()` 现在会绑定两个 attribute：

```text
vertexMC -> VertexBuffer
normalMC -> NormalBuffer
```

其中 `normalMC` 表示 model coordinates 下的法线。

### Light Uniforms

Mapper 新增：

```text
SetLight(vtkLight*)
```

渲染准备阶段会把灯光写入 shader uniform：

```text
lightDirection
lightColor
```

当前 `lightColor` 会把灯光颜色乘以 intensity：

```text
lightColor = light.Color * light.Intensity
```

## 这样设计的好处

- 把 shader 光照需要的输入数据完整串起来。
- 让 `vtkLight` 开始进入现代 mapper 的 shader uniform 路径。
- 为后续真正的 shader lighting 公式做准备。
- 测试可以直接验证 normal buffer、VAO attribute 和 light uniforms。
- 仍然保持 fixed pipeline 实际显示路径，避免一次切换太多。

## 做了哪些简化

Stage 27 暂时不实现：

```text
真实 GLSL 光照公式
真实 glUniform 调用
世界坐标/视图坐标下的法线矩阵
多灯光数组
环境光、镜面光
双面光照
```

当前只实现：

```text
normal buffer
normalMC attribute
lightDirection uniform
lightColor uniform
mapper 持有一个 vtkLight 指针
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage27.cpp
```

它验证：

```text
mapper 能上传 normal buffer
VAO 能绑定 normalMC
lightDirection/lightColor uniform 会被写入 shader
lightColor 会包含 light intensity
```

再看源码：

```text
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkOpenGLBufferObject.h
MiniVTK/vtkOpenGLVertexArrayObject.h
MiniVTK/vtkShaderProgram.h
MiniVTK/vtkLight.h
```

最重要的调用链是：

```text
mapper.Render(property)
  -> BuildBufferObjects()
  -> 上传 VertexBuffer 和 NormalBuffer
  -> BindVertexArray()
  -> 绑定 vertexMC 和 normalMC
  -> ApplyLightingUniforms()
  -> 写入 lightDirection/lightColor
```
