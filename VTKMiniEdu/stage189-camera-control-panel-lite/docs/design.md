# Stage 189 设计说明：Camera Control Panel Lite

## 目标

Stage 189 加入一个轻量相机控制面板：

```text
vtkCameraControlPanelLite
```

它保存一组相机编辑参数，并一次性应用到目标 `vtkCamera`，包括相机位置、焦点、上方向、平行投影开关、平行缩放和裁剪范围。

## 为什么这样设计

真实 VTK 程序里，相机经常由鼠标交互、菜单、快捷键、脚本或属性面板共同控制。完整实现会牵涉 UI 控件、事件分发、渲染刷新和状态同步。

本阶段只保留最小结构：

```text
控制面板缓存值 -> Apply() -> vtkCamera
```

这样可以把“用户输入层”和“相机对象”之间的边界看清楚。学习时重点放在相机参数如何进入渲染管线，而不是被 GUI 细节分散注意力。

## 新增类

新增：

```text
vtkCameraControlPanelLite
```

核心接口：

```text
SetCamera(camera)
GetCamera()
SetPosition(x, y, z)
SetFocalPoint(x, y, z)
SetViewUp(x, y, z)
SetParallelProjection(value)
SetParallelScale(value)
SetClippingRange(nearPlane, farPlane)
Apply()
```

## 方法

内部保存：

```text
vtkCamera* Camera
Position
FocalPoint
ViewUp
ParallelProjection
ParallelScale
ClippingNear
ClippingFar
```

`Apply()` 会检查是否存在目标 camera。没有目标 camera 时返回 `false`；存在目标 camera 时，把缓存值写入 `vtkCamera`：

```text
SetPosition()
SetFocalPoint()
SetViewUp()
SetParallelProjection()
SetParallelScale()
SetClippingRange()
```

## 这样做的好处

- 不修改已有 `vtkCamera`。
- 把控制面板的编辑状态和相机对象分开。
- 后续可以复用同一个类接入文本命令、脚本或真正 GUI。
- 测试可以直接验证相机参数是否被写入。
- 代码很小，便于观察 VTK 中“外部控制对象 -> 核心渲染对象”的常见封装方式。

## 测试覆盖

测试验证：

- 没有关联 camera 时 `Apply()` 失败。
- 能保存目标 camera 指针。
- 能应用相机位置。
- 能应用焦点。
- 能应用上方向。
- 能应用平行投影模式。
- 能应用平行缩放。
- 能应用裁剪范围。

## 和前面阶段的关系

Stage 9：

```text
vtkCamera -> 提供视图矩阵、投影矩阵和基础相机操作
```

Stage 188：

```text
vtkPropertyEditorLite -> 运行时编辑 vtkProperty
```

Stage 189：

```text
vtkCameraControlPanelLite -> 运行时编辑 vtkCamera
```

这两个 editor/control panel 都采用“缓存参数再 Apply”的方式，为后续统一命令控制 viewer 做准备。

## 本阶段边界

本阶段刻意不做：

- 不做 GUI 控件。
- 不自动刷新 render window。
- 不绑定鼠标交互事件。
- 不做相机动画。
- 不做 undo/redo。
- 不保存相机预设文件。

这些内容可以在后续 mini console、脚本场景和 viewer 工具阶段继续扩展。
