# Stage 4 设计说明：Actor Property

## 目标

Stage 4 在 Stage 3 的相机模型基础上，引入 `vtkProperty`，把对象外观状态从 `vtkActor` 中拆出来。

本阶段新增的能力：

```text
颜色
surface / wireframe / points 显示模式
线宽
点大小
```

核心链路变成：

```text
vtkActor
  -> vtkProperty
  -> vtkPolyDataMapper
  -> OpenGL state
```

## 为什么 VTK 需要这个概念

`vtkActor` 表示“场景中的一个可渲染对象”，但对象外观本身是另一类信息。例如：

```text
这个对象是什么颜色？
用面显示、线框显示，还是点显示？
线宽是多少？
点大小是多少？
是否有材质、透明度、纹理？
```

如果所有状态都直接塞进 `vtkActor`，Actor 会越来越大，也不利于理解职责边界。

VTK 把外观状态放到 `vtkProperty` 中，这样可以形成更清楚的分工：

```text
Actor    ：表示场景对象，持有 mapper 和 property
Property ：表示显示外观
Mapper   ：把数据和 property 转换成底层图形 API 调用
```

Stage 4 只实现最基础的 property，用来学习这个分层思想。

## 主要变化

### `vtkProperty`

新增 `vtkProperty.h`，保存：

```text
Color
Representation
LineWidth
PointSize
```

其中 `Representation` 有三种：

```text
Surface
Wireframe
Points
```

对应接口：

```text
SetColor()
GetColor()
SetRepresentationToSurface()
SetRepresentationToWireframe()
SetRepresentationToPoints()
GetRepresentation()
SetLineWidth()
GetLineWidth()
SetPointSize()
GetPointSize()
```

### `vtkActor`

Stage 3 中，Actor 只保存 Mapper。

Stage 4 中，Actor 增加默认 Property：

```text
vtkPolyDataMapper* Mapper
vtkProperty Property
```

并提供：

```text
GetProperty()
```

渲染时，Actor 把 Property 传给 Mapper：

```text
Mapper->Render(&Property)
```

### `vtkPolyDataMapper`

Mapper 的 `Render()` 接收 `vtkProperty*`，并把 property 转成 OpenGL 状态：

```text
glColor3d()
glLineWidth()
glPointSize()
glPolygonMode()
```

然后继续按 Stage 3 的方式遍历三角形并调用：

```text
glNormal3d()
glVertex3d()
```

## 这样设计的好处

- Actor 的职责更清楚：它表示“谁在场景中”。
- Property 的职责更清楚：它表示“这个对象看起来什么样”。
- Mapper 的职责更接近 VTK：既处理几何数据，也把显示属性翻译为图形 API 状态。
- 后续可以继续扩展透明度、材质、纹理，而不需要污染 Actor。
- 同一个学习链路仍然很短，源码量可控。

## 做了哪些简化

Stage 4 暂时不实现：

```text
ambient/diffuse/specular 材质参数
opacity 透明度
纹理
背面属性
边显示
透明排序
复杂 OpenGL 状态缓存
```

`vtkProperty` 也没有做引用计数或共享所有权。每个 Actor 内部直接持有一个默认 Property，便于阅读。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage04.cpp
```

它说明 Stage 4 期望支持哪些 property 行为。

再看：

```text
MiniVTK/vtkProperty.h
MiniVTK/vtkActor.h
MiniVTK/vtkPolyDataMapper.h
Demo/main.cpp
```

最重要的调用链是：

```text
Demo/main.cpp
  -> actor.GetProperty()->SetColor(...)
  -> vtkActor::Render()
  -> vtkPolyDataMapper::Render(vtkProperty*)
  -> glColor / glPolygonMode / glLineWidth / glPointSize
  -> glVertex
```

