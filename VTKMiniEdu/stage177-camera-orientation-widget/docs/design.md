# Stage 177 设计说明：Camera Orientation Widget

## 目标

Stage 177 加入一个最小相机方向 widget：

```text
vtkCameraOrientationWidget
```

它不负责真实绘制小坐标轴，而是先把“从主相机提取方向，再提供给方向标记使用”这条关系独立出来。

## 为什么这样设计

真实 VTK 里，相机方向控件通常和 orientation marker、axes actor、renderer viewport、交互器一起工作。为了保持源码足够少，本阶段只保留核心教学问题：

```text
Camera position/focal point/view up -> forward/up/right 三个方向
```

这样可以先看清楚 VTK 如何把相机状态翻译为一个 overlay widget 所需的方向信息，而不被窗口嵌套、文字标注和真实 OpenGL 绘制分散注意力。

## 新增类

新增：

```text
vtkCameraOrientationWidget
```

核心接口：

```text
SetCamera(camera)
GetCamera()
SetAxesActor(axes)
GetAxesActor()
UpdateFromCamera()
GetForwardDirection()
GetUpDirection()
GetRightDirection()
```

## 方法

`vtkCameraOrientationWidget` 保存两个外部对象指针：

```text
vtkCamera* Camera
vtkAxesActor* AxesActor
```

`UpdateFromCamera()` 从相机计算三个方向：

```text
Forward = normalize(FocalPoint - Position)
Up      = normalize(ViewUp)
Right   = normalize(cross(Forward, Up))
Up      = normalize(cross(Right, Forward))
```

最后一步重新计算 `Up`，是为了让 `Forward`、`Right`、`Up` 形成更稳定的正交方向组。

## 这样做的好处

- 把相机方向提取逻辑从真实渲染中分离出来，便于单元测试。
- 复用已有 `vtkCamera` 和 `vtkAxesActor`，不提前引入复杂 overlay renderer。
- 让后续 stage 可以继续扩展方向标记绘制、屏幕角落布局和交互同步。
- 源码很短，适合作为阅读真实 VTK orientation marker 相关代码前的准备。

## 测试覆盖

测试验证：

- 没有关联相机时，`UpdateFromCamera()` 返回失败。
- widget 能保存 `vtkCamera` 和 `vtkAxesActor` 指针。
- 相机位于 `(0,-5,0)`、看向原点、`ViewUp=(0,0,1)` 时：

```text
Forward = (0,1,0)
Up      = (0,0,1)
Right   = (1,0,0)
```

- 相机移动后再次 `UpdateFromCamera()` 会刷新缓存方向。

## 和前面阶段的关系

Stage 50：

```text
vtkAxesActor -> 表达本地 X/Y/Z 坐标轴
```

Stage 51：

```text
vtkOrientationMarkerWidget -> 管理方向标记和 viewport
```

Stage 177：

```text
vtkCameraOrientationWidget -> 从相机提取方向，供方向标记同步使用
```

## 本阶段边界

本阶段刻意不做：

- 不创建独立 overlay renderer。
- 不绘制真实屏幕角落坐标轴。
- 不处理鼠标点击方向轴后的相机跳转。
- 不修改 `vtkAxesActor` 的几何数据。
- 不接入真实 OpenGL 矩阵栈。

这些内容留给后续 stage 继续拆解。
