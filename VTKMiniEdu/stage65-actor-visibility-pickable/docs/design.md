# Stage 65 设计说明：Actor Visibility Pickable

## 目标

Stage 65 给 `vtkActor` 增加三个基础状态：

```text
Visibility
Pickable
Dragable
```

并让这些状态影响渲染、bounds 计算和拾取。

## 为什么需要这个阶段

真实 VTK 中，一个对象加入 renderer 后，不代表它每一帧都应该显示、参与拾取或允许交互拖动。

常见需求包括：

```text
暂时隐藏某个 actor
显示但禁止拾取
允许拾取但禁止拖拽
隐藏对象不影响 ResetCamera
```

Stage 65 先把这些开关放在 `vtkActor` 上，建立最小行为闭环。

## 主要设计

`vtkActor` 新增：

```text
SetVisibility()
GetVisibility()
SetPickable()
GetPickable()
SetDragable()
GetDragable()
```

默认值全部为启用：

```text
Visibility = true
Pickable = true
Dragable = true
```

行为连接：

```text
Visibility=false -> Render() 不绘制
Visibility=false -> GetBounds() 返回空 bounds
Visibility=false -> Renderer 不纳入 visible bounds
Pickable=false   -> vtkPicker 跳过该 actor
Dragable=false   -> 当前只保存状态，留给后续 widget/交互使用
```

## 这样设计的好处

- Actor 的显示状态开始影响 renderer 的实际行为。
- `ResetCamera()` 使用的 visible bounds 不再包含隐藏对象。
- Picker 可以区分“可见”和“可拾取”。
- `Dragable` 先保留为状态，为后续交互组件铺路。

## 做了哪些简化

Stage 65 暂时不实现：

```text
vtkProp 级别的 Visibility
vtkProp3D 级别的 Pickable
AllocatedRenderTime
UseBounds
事件通知 Modified
拖拽行为本身
```

当前只实现：

```text
Actor 状态开关
Renderer bounds/render 跳过不可见 Actor
Picker 跳过不可见或不可拾取 Actor
最小状态测试
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage65.cpp
```

再看源码：

```text
MiniVTK/vtkActor.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkPicker.h
```

这一阶段的重点是理解：renderer 中存在一个对象，不等于它应该参与显示、相机范围和拾取。
