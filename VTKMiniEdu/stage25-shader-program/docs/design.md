# Stage 25 设计说明：Shader Program

## 目标

Stage 25 引入教学版 shader program：

```text
vtkShaderProgram
```

并让 `vtkOpenGLPolyDataMapper` 能创建一个默认 shader program。

## 为什么需要这个阶段

前面阶段已经有：

```text
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
```

这两者解决了“顶点数据在哪里”和“顶点 attribute 如何绑定”的问题。现代 OpenGL 还需要 shader program 来决定：

```text
顶点如何变换
片元如何着色
uniform 如何传入
attribute 如何定位
```

Stage 25 先实现一个不依赖真实 OpenGL context 的教学版 `vtkShaderProgram`，让 shader program 的职责和 mapper 的关系先清晰起来。

## 主要设计

### `vtkShaderProgram`

新增文件：

```text
MiniVTK/vtkShaderProgram.h
```

提供：

```text
SetVertexShaderSource()
SetFragmentShaderSource()
CompileAndLink()
GetLinked()
GetAttributeLocation()
SetUniform()
HasUniform()
GetUniform()
```

当前 `CompileAndLink()` 只做最小校验：

```text
vertex shader source 非空
fragment shader source 非空
```

如果两段源码都存在，就认为 program linked。

### Attribute Location

`GetAttributeLocation(name)` 会给每个 attribute 分配一个稳定编号：

```text
vertexMC -> 0
normalMC -> 1
```

同一个名字重复查询会返回同一个 location。

这为后续 VAO 和 shader attribute 匹配做准备。

### Uniform

当前 uniform 只支持最小的三分量向量：

```text
SetUniform(name, x, y, z)
```

这足够表达一个教学用颜色：

```text
diffuseColor
```

### `vtkOpenGLPolyDataMapper`

Mapper 新增：

```text
BuildShaderProgram()
GetShaderProgram()
```

默认 shader 中使用：

```text
attribute vec3 vertexMC
uniform vec3 diffuseColor
```

其中 `vertexMC` 和 Stage 24 的 VAO attribute 名称保持一致。

## 这样设计的好处

- 把 shader program 作为独立对象引入，而不是写死在 mapper 内。
- 让 VAO 的 attribute 名称和 shader attribute 建立联系。
- 以后可以继续扩展 uniform、attribute、shader source 替换。
- 不依赖真实 OpenGL context，测试稳定，源码短。
- 为 Stage 26 的 modern polydata mapper 打基础。

## 做了哪些简化

Stage 25 暂时不实现：

```text
真实 glCreateShader
真实 glCompileShader
真实 glLinkProgram
真实 glUseProgram
编译错误日志
矩阵 uniform
多 shader 类型
shader replacement
```

当前只实现：

```text
保存 shader source
模拟 compile/link 状态
稳定分配 attribute location
保存简单 vec3 uniform
mapper 创建默认 shader program
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage25.cpp
```

它验证：

```text
shader source 非空时可以 link
空 shader source 不能 link
attribute location 稳定
uniform 可以保存和读取
mapper 能创建默认 shader program
```

再看源码：

```text
MiniVTK/vtkShaderProgram.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkOpenGLVertexArrayObject.h
```

最重要的调用链是：

```text
mapper.BuildShaderProgram()
  -> Shader.SetVertexShaderSource(...)
  -> Shader.SetFragmentShaderSource(...)
  -> Shader.CompileAndLink()
  -> Shader.GetAttributeLocation("vertexMC")
```
