# Stage 39 设计说明：Selection Highlight

## 目标

Stage 39 把拾取结果转成可见的 Actor 级高亮状态。

新增能力：

```text
vtkActor::SetSelected()
vtkActor::GetSelected()
vtkActor::SetHighlightColor()
vtkActor::GetActiveProperty()
vtkRenderer::SetSelectedActor()
vtkRenderer::GetSelectedActor()
vtkRenderer::ClearSelection()
```

## 为什么需要这个阶段

前面已经有 `vtkPicker`，它能回答：

```text
射线命中了哪个 Actor？
```

但对用户来说，选择结果必须能在窗口里看出来。也就是说：

```text
Picking 是交互计算结果
Highlight 是渲染表现
```

Stage 39 建立这条最小链路：picker 找到 Actor，renderer 保存当前选中 Actor，Actor 在渲染时使用高亮 property。

## 主要设计

### `vtkActor`

`vtkActor` 新增：

```text
Selected
HighlightProperty
```

并提供：

```text
SetSelected()
GetSelected()
GetHighlightProperty()
SetHighlightColor()
GetActiveProperty()
```

`GetActiveProperty()` 的规则是：

```text
未选中：返回普通 Property
已选中：返回 HighlightProperty
```

`Render()` 也改为使用 active property：

```text
Mapper->Render(GetActiveProperty())
```

### `vtkRenderer`

`vtkRenderer` 新增：

```text
SelectedActor
```

并提供：

```text
SetSelectedActor()
GetSelectedActor()
ClearSelection()
```

设置新的 selected actor 时，renderer 会自动清除旧 actor 的 selected 状态，并设置新 actor 的 selected 状态。

## 这样设计的好处

- Picker、Renderer、Actor 的职责清楚。
- Actor 自己决定普通外观和高亮外观的切换。
- Renderer 只保存当前选择，不直接修改颜色值。
- 后续可以把高亮绘制搬到专门的 RenderPass。
- 测试不依赖真实 OpenGL，只验证选择状态和 active property。

## 做了哪些简化

Stage 39 暂时不实现：

```text
点/边/面子对象选择
多选集合
vtkSelection
vtkSelectionNode
硬件 selection buffer
轮廓描边
半透明覆盖 pass
鼠标点击到 picker 的完整窗口坐标链路
```

当前只实现：

```text
Actor 级选择
单个 SelectedActor
高亮颜色
普通 property 和 highlight property 切换
ClearSelection()
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage39.cpp
```

它验证：

```text
Picker 能命中 Actor
Renderer 能保存 selected actor
Actor 进入 selected 状态
GetActiveProperty() 返回高亮 property
ClearSelection() 清除选择状态
未选中时 GetActiveProperty() 返回普通 property
```

再看源码：

```text
MiniVTK/vtkPicker.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkActor.h
```

最重要的调用链是：

```text
picker.PickRay(...)
renderer.SetSelectedActor(picker.GetActor())
actor.Render()
  -> actor.GetActiveProperty()
  -> mapper.Render(activeProperty)
```
