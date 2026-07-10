# Stage 3 设计说明：Camera Model

## 目标

Stage 3 在 Stage 2 的交互渲染基础上，把相机从简化的角度模型升级为更接近 VTK 的相机模型：

```text
position
focalPoint
viewUp
```

Stage 2 的相机只保存：

```text
azimuth
elevation
distance
```

这种写法容易理解，但它更像一个“环绕控制器”，不是一个真正的相机对象。Stage 3 的目标是让 `vtkCamera` 直接保存观察位置、焦点和向上方向，让 `vtkWin32OpenGLRenderWindow` 只负责把这些参数传给 `gluLookAt()`。

## 为什么 VTK 需要这个概念

真实 3D 渲染中，相机不是简单的两个角度加一个距离。一个相机至少需要描述：

- 眼睛在哪里：`position`
- 看向哪里：`focalPoint`
- 画面上方朝向哪里：`viewUp`

这些状态决定了 view matrix。VTK 的 `vtkCamera` 之所以比 Stage 2 复杂，是因为它要支持：

```text
旋转观察
平移观察
缩放观察
ResetCamera
Picker 射线生成
包围盒适配
并行投影
裁剪范围
```

Stage 3 只先保留最基础的三项状态，为后续 transform、bounds、picker 打基础。

## 主要变化

### `vtkCamera`

Stage 3 的 `vtkCamera` 保存：

```text
vtkVec3 Position
vtkVec3 FocalPoint
vtkVec3 ViewUp
```

新增接口：

```text
SetPosition()
GetPosition()
SetFocalPoint()
GetFocalPoint()
SetViewUp()
GetViewUp()
GetDistance()
```

保留交互所需方法：

```text
Azimuth()
Elevation()
Dolly()
```

但这些方法不再只是修改角度数值，而是直接修改 `Position` 或 `ViewUp`。

### `vtkTypes`

为了让相机计算保持简单，Stage 3 在 `vtkTypes.h` 中加入少量向量函数：

```text
vtkAdd
vtkSubtract
vtkScale
vtkDot
vtkCross
vtkLength
vtkNormalize
vtkRotateAroundAxis
```

这些函数不是完整数学库，只服务于相机 orbit 和 dolly。

### `vtkWin32OpenGLRenderWindow`

Stage 2 中，RenderWindow 自己根据 azimuth/elevation/distance 计算相机位置。

Stage 3 中，RenderWindow 改成：

```text
vtkCamera* camera = renderer->GetActiveCamera()
position   = camera->GetPosition()
focalPoint = camera->GetFocalPoint()
viewUp     = camera->GetViewUp()
gluLookAt(position, focalPoint, viewUp)
```

这样相机状态集中在 `vtkCamera`，窗口只负责 OpenGL 调用。

## 这样设计的好处

- `vtkCamera` 更像真实 VTK 的相机对象。
- RenderWindow 不再持有相机计算逻辑，职责更清楚。
- 后续实现 `ResetCamera()`、picker、bounds 时，可以直接使用 position/focalPoint/viewUp。
- InteractorStyle 仍然只表达“旋转/缩放”意图，不关心 OpenGL。
- 仍然保持源码很少，适合学习。

## 做了哪些简化

Stage 3 暂时不实现：

```text
并行投影
裁剪范围自动计算
完整 view matrix 类
完整 projection matrix 类
复杂相机 roll/yaw/pitch
相机 transform
```

`Azimuth()` 和 `Elevation()` 只实现最小 orbit 行为。它们通过向量绕轴旋转改变 camera position，而不是完整复刻 VTK 相机所有边界处理。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage03.cpp
```

它说明了 Stage 3 期望的相机行为。

再看：

```text
MiniVTK/vtkTypes.h
MiniVTK/vtkCamera.h
MiniVTK/vtkInteractorStyleTrackballCamera.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

最重要的调用链是：

```text
WM_MOUSEMOVE
  -> vtkInteractorStyleTrackballCamera::OnMouseMove()
  -> vtkCamera::Azimuth()/Elevation()
  -> vtkCamera 修改 Position/ViewUp
  -> vtkWin32OpenGLRenderWindow::Render()
  -> gluLookAt(Position, FocalPoint, ViewUp)
```

