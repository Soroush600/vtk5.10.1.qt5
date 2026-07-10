# Stage 63 设计说明：Prop Base

## 目标

Stage 63 提炼最小 `vtkProp`：

```text
vtkProp
vtkActor : public vtkProp
```

它为后续 Actor、AxesActor、Widget Representation、Overlay 对象提供共同的可渲染对象基类。

## 为什么需要这个阶段

前 62 个阶段里，renderer 主要管理 `vtkActor`。但真实 VTK 的 renderer 面向的是更抽象的 prop：

```text
vtkProp
  vtkProp3D
    vtkActor
    vtkVolume
  vtkActor2D
```

这样 renderer 不必只认识一种对象。坐标轴、方向标、二维文字、widget 表示物都可以作为 prop 被统一组织。

Stage 63 先建立这个抽象边界，不急着重写 renderer 的集合类型。

## 主要设计

新增文件：

```text
MiniVTK/vtkProp.h
```

`vtkProp` 当前只包含：

```text
IsA()
Render()
GetRenderCount()
MarkRendered()
```

`vtkActor` 改为：

```text
class vtkActor : public vtkProp
```

并在自己的 `Render()` 入口调用 `MarkRendered()`。

## 这样设计的好处

- 先建立类型层次，不立刻牵动 renderer、picker、widget 等大量代码。
- `vtkActor` 仍保留 mapper、property、transform 等具体职责。
- 测试可以通过 `vtkProp* prop = &actor` 验证多态边界。
- 后续提炼 `vtkProp3D`、`vtkPropCollection`、renderer prop 列表时有稳定基础。

## 做了哪些简化

Stage 63 暂时不实现：

```text
vtkProp3D
visibility
pickable
allocated render time
renderer 的 vtkProp 集合
2D prop
overlay prop
```

当前只实现：

```text
vtkProp 基类
Actor 继承 vtkProp
统一 Render 入口
公共渲染计数
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage63.cpp
```

再看源码：

```text
MiniVTK/vtkProp.h
MiniVTK/vtkActor.h
MiniVTK/vtkRenderer.h
```

这一阶段的重点是理解：renderer 最终不应该只认识 actor，而应该认识“可以参与渲染的对象”。
