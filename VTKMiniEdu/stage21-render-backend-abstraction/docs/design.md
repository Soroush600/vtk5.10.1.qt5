# Stage 21 设计说明：Render Backend Abstraction

## 目标

Stage 21 开始把“公共 VTK API”和“OpenGL 后端实现”拆开。

本阶段新增：

```text
vtkMapper
vtkOpenGLPolyDataMapper
```

并调整：

```text
vtkPolyDataMapper
```

拆分后的关系是：

```text
vtkMapper
  -> vtkPolyDataMapper
       -> vtkOpenGLPolyDataMapper
```

## 为什么需要这个阶段

Stage 01 到 Stage 20 中，`vtkPolyDataMapper` 同时做两件事：

```text
保存输入数据连接
直接调用 OpenGL 绘制三角形
```

这对教学早期很直观，但不接近真实 VTK 的结构。真实 VTK 中，经常会区分：

```text
公共类：表达 VTK API 和数据语义
后端类：负责 OpenGL / 其他图形 API 的具体实现
```

Stage 21 先做最小拆层，让后续可以继续加入：

```text
OpenGL state cache
VBO
VAO
Shader
GPU 资源缓存
```

## 主要设计

### `vtkMapper`

`vtkMapper` 是最小抽象基类。

它提供：

```text
IsA(typeName)
Update()
Render(vtkProperty*)
```

其中 `Render()` 是纯虚函数，表示具体 mapper 必须实现渲染行为。

### `vtkPolyDataMapper`

`vtkPolyDataMapper` 现在只负责 PolyData 相关的公共逻辑：

```text
SetInputData()
SetInputConnection()
GetInput()
Update()
```

它仍然保留 VTK 用户熟悉的类名，但不再直接承担 OpenGL 绘制细节。

### `vtkOpenGLPolyDataMapper`

`vtkOpenGLPolyDataMapper` 继承自 `vtkPolyDataMapper`。

它负责把 PolyData 和 Property 翻译成 OpenGL 固定管线调用：

```text
glColor
glLineWidth
glPointSize
glPolygonMode
glBegin(GL_TRIANGLES)
glNormal
glVertex
```

这一步把“数据连接”和“图形后端实现”分开。

### `vtkActor`

`vtkActor` 仍然持有：

```text
vtkPolyDataMapper*
```

这意味着 Actor 只依赖 PolyData mapper 的公共接口。实际传入的是：

```text
vtkOpenGLPolyDataMapper
```

后续如果继续拆更深，可以再把 Actor 改成只依赖 `vtkMapper*`。

## 这样设计的好处

- 保留前面阶段的使用方式，不让 API 一次变化太大。
- 明确 `vtkPolyDataMapper` 和 OpenGL 绘制代码的边界。
- 为后续 VBO、VAO、Shader 做准备。
- 可以开始对照真实 VTK 中 `vtkPolyDataMapper` 与 `vtkOpenGLPolyDataMapper` 的关系。
- 源码仍然短，适合作为“后端拆层”的第一步。

## 做了哪些简化

Stage 21 暂时不实现：

```text
vtkOpenGLRenderer
vtkOpenGLRenderWindow
运行时后端选择
对象工厂自动创建 OpenGL mapper
Mapper 的完整 RTTI 宏
多种图形后端
```

当前只实现：

```text
mapper 抽象基类
PolyData mapper 公共连接层
OpenGL PolyData mapper 实现层
Demo 显式使用 vtkOpenGLPolyDataMapper
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage21.cpp
```

它验证：

```text
vtkOpenGLPolyDataMapper 可以当作 vtkPolyDataMapper 使用
vtkOpenGLPolyDataMapper 可以当作 vtkMapper 使用
IsA 能识别三层类型
Actor bounds 仍能通过 mapper 抽象正常工作
```

再看源码：

```text
MiniVTK/vtkMapper.h
MiniVTK/vtkPolyDataMapper.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkActor.h
Demo/main.cpp
```

最重要的调用链是：

```text
actor.Render()
  -> mapper.Render(property)
  -> vtkOpenGLPolyDataMapper::Render(property)
  -> mapper.Update()
  -> 读取 vtkPolyData
  -> 调用 OpenGL 绘制
```
