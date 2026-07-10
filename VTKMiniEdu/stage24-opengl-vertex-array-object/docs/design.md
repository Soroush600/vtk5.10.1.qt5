# Stage 24 设计说明：OpenGL Vertex Array Object

## 目标

Stage 24 在 Stage 23 的 buffer object 基础上，引入教学版：

```text
vtkOpenGLVertexArrayObject
```

它负责记录：

```text
attribute 名称
attribute 对应的 buffer
每个 attribute 的 component 数量
```

并让 `vtkOpenGLPolyDataMapper` 把顶点 buffer 绑定到：

```text
vertexMC
```

## 为什么需要这个阶段

Stage 23 已经把 PolyData 顶点展开到了 `vtkOpenGLBufferObject`。但真实 OpenGL 绘制时，不只是有 buffer，还要告诉 OpenGL：

```text
哪个 buffer 是顶点坐标
每个顶点有几个分量
shader 里的哪个 attribute 读取它
```

VAO 的核心作用就是保存这类“顶点输入布局”。Stage 24 先实现一个不依赖真实 OpenGL context 的教学版 VAO，让这个概念变清楚。

## 主要设计

### `vtkOpenGLVertexArrayObject`

新增文件：

```text
MiniVTK/vtkOpenGLVertexArrayObject.h
```

提供：

```text
Bind()
Release()
GetIsBound()
AddAttributeArray(name, buffer, components)
HasAttribute(name)
GetAttributeComponents(name)
GetAttributeBuffer(name)
GetNumberOfAttributes()
```

当前它只在 CPU 侧记录绑定关系：

```text
attribute name -> vtkOpenGLBufferObject*
attribute name -> component count
```

### `vtkOpenGLPolyDataMapper::BindVertexArray()`

`vtkOpenGLPolyDataMapper` 新增：

```text
BindVertexArray()
GetVertexArrayObject()
```

`BindVertexArray()` 会：

```text
BuildBufferObjects()
VertexArrayObject.Bind()
VertexArrayObject.AddAttributeArray("vertexMC", &VertexBuffer, 3)
```

其中 `vertexMC` 表示 model coordinates 下的顶点坐标，这个名字为后续 shader 阶段做准备。

## 这样设计的好处

- 把“顶点数据”和“顶点输入布局”分开。
- 为后续 shader program 做准备。
- Mapper 里开始形成真实 OpenGL 后端常见的资源组合：State + BufferObject + VertexArrayObject。
- 测试可以不依赖 OpenGL context，先验证布局绑定关系。
- 代码量小，便于理解 VAO 的职责。

## 做了哪些简化

Stage 24 暂时不实现：

```text
真实 glGenVertexArrays
真实 glBindVertexArray
真实 glVertexAttribPointer
attribute location 查询
normal/color/texcoord attribute
VAO 和 shader program 的匹配
```

当前只实现：

```text
CPU 侧 VAO 绑定记录
vertexMC attribute
顶点 buffer 和 attribute 的关系
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage24.cpp
```

它验证：

```text
VAO 可以 Bind/Release
VAO 可以记录 attribute 到 buffer 的绑定
Mapper 可以把 VertexBuffer 绑定为 vertexMC
```

再看源码：

```text
MiniVTK/vtkOpenGLVertexArrayObject.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkOpenGLBufferObject.h
```

最重要的调用链是：

```text
mapper.BindVertexArray()
  -> mapper.BuildBufferObjects()
  -> VertexArrayObject.Bind()
  -> VertexArrayObject.AddAttributeArray("vertexMC", &VertexBuffer, 3)
```
