# Stage 26 设计说明：Modern PolyData Mapper

## 目标

Stage 26 把前面几个 OpenGL 后端对象串成一条明确的现代 mapper 资源准备路径：

```text
vtkOpenGLState
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
vtkShaderProgram
```

`vtkOpenGLPolyDataMapper::Render()` 现在会先准备这些资源，再记录一次 draw call。

## 为什么需要这个阶段

Stage 21 到 Stage 25 分别引入了：

```text
后端 mapper 拆层
OpenGL 状态缓存
BufferObject
VertexArrayObject
ShaderProgram
```

但这些对象如果只是孤立存在，还不能体现 mapper 的核心职责。真实 VTK 的 OpenGL mapper 会在渲染时把这些资源组织起来：

```text
更新输入数据
上传顶点 buffer
绑定 VAO
准备 shader
设置 uniform
发出 draw call
```

Stage 26 做的就是把这条链路显式串起来。

## 主要设计

### `PrepareModernResources()`

`vtkOpenGLPolyDataMapper` 新增：

```text
PrepareModernResources(vtkProperty*)
```

它按顺序执行：

```text
State.ApplyProperty(property)
BuildBufferObjects()
BindVertexArray()
Shader.SetUniform("diffuseColor", property color)
记录 LastDrawVertexCount
增加 DrawCallCount
```

### DrawCall 记录

新增两个教学辅助状态：

```text
DrawCallCount
LastDrawVertexCount
```

测试可以用它们观察：

```text
Render 是否走了现代资源路径
本次绘制使用了多少展开后的顶点
```

### 保留 fixed pipeline 绘制

当前 Windows demo 仍然保留旧的：

```text
glBegin(GL_TRIANGLES)
glNormal
glVertex
glEnd
```

也就是说 Stage 26 不是一次性切换到真实 shader 绘制，而是先建立现代 mapper 的资源准备结构。这样窗口仍然能稳定显示，源码也更容易逐步理解。

## 这样设计的好处

- 把 21-25 的分散概念连接成完整 mapper 流程。
- 可以看到 Property 如何变成 state 和 shader uniform。
- 可以看到 PolyData 如何变成 VertexBuffer 和 VAO attribute。
- 为后续 shader lighting 和真正替换 fixed pipeline 做准备。
- 保持教学节奏，不在一个阶段里同时引入太多真实 OpenGL 细节。

## 做了哪些简化

Stage 26 暂时不实现：

```text
真实 glDrawArrays
真实 glUseProgram
真实 glBindVertexArray
真实 shader attribute pointer
移除 fixed pipeline
索引绘制
多 primitive 类型绘制
```

当前只实现：

```text
现代 mapper 资源准备链路
diffuseColor uniform
vertexMC attribute 绑定
draw call 计数
绘制顶点数记录
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage26.cpp
```

它验证：

```text
Render 会记录 draw call
Render 会准备 shader、VAO 和 vertex buffer
Render 会把 property color 写入 diffuseColor uniform
重复 Render 不会重复上传未变化的顶点数据
```

再看源码：

```text
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkOpenGLState.h
MiniVTK/vtkOpenGLBufferObject.h
MiniVTK/vtkOpenGLVertexArrayObject.h
MiniVTK/vtkShaderProgram.h
```

最重要的调用链是：

```text
mapper.Render(property)
  -> PrepareModernResources(property)
  -> State.ApplyProperty(property)
  -> BuildBufferObjects()
  -> BindVertexArray()
  -> Shader.SetUniform("diffuseColor", ...)
  -> 记录 draw call
```
