# Stage 19 设计说明：View Angle

## 目标

Stage 19 把 OpenGL 透视投影中的视角参数提炼到 `vtkCamera`：

```text
vtkCamera::SetViewAngle()
vtkCamera::GetViewAngle()
```

并让两个地方使用它：

```text
vtkRenderer::ResetCamera()
vtkWin32OpenGLRenderWindow::Render()
```

## 为什么需要 ViewAngle

上一阶段已经把 near/far 裁剪范围放进了 `vtkCamera`，但透视投影里还有一个重要参数：

```text
视角 ViewAngle
```

在 OpenGL 固定管线里，它最终会进入：

```text
gluPerspective(viewAngle, aspect, nearPlane, farPlane)
```

视角越小，画面越像长焦镜头；为了看完整同一个模型，相机通常需要退得更远。视角越大，画面越像广角镜头，相机可以离模型更近。

## 主要设计

### `vtkCamera` 保存视角

`vtkCamera` 新增成员：

```text
ViewAngle
```

默认值是：

```text
35.0
```

这和前面阶段窗口里硬编码的 `gluPerspective(35.0, ...)` 保持一致。

`SetViewAngle()` 只接受合理范围：

```text
0 < angle < 180
```

非法值会被忽略，避免把投影矩阵变成无意义状态。

### `ResetCamera()` 使用视角估算距离

Stage 17 中的相机距离是：

```text
distance = radius * 3.0
```

这只是经验值。Stage 19 改成和视角相关：

```text
distance = radius / tan(viewAngle / 2)
```

含义是：

```text
同样大小的 bounds
ViewAngle 越小，tan(viewAngle / 2) 越小
distance 越大
```

这样 `ResetCamera()` 的行为就和透视投影参数建立了联系。

### RenderWindow 使用相机视角

窗口渲染时不再硬编码 35 度：

```text
viewAngle = camera->GetViewAngle()
gluPerspective(viewAngle, aspect, nearPlane, farPlane)
```

这一步继续展示 MiniVTK 的封装方向：

```text
vtkCamera 保存渲染参数
vtkRenderWindow 把参数翻译成 OpenGL 调用
```

## 这样设计的好处

- 消除 `gluPerspective` 中的视角硬编码。
- 让 `ResetCamera()` 和投影参数保持一致。
- 可以通过相机 API 控制画面透视效果。
- 保持代码短，便于观察 VTK 状态对象到 OpenGL 调用的传递过程。
- 为后续平行投影、投影矩阵封装打基础。

## 做了哪些简化

Stage 19 暂时不实现：

```text
水平视角和垂直视角换算
窗口宽高比对 ResetCamera 距离的修正
UseHorizontalViewAngle
显式投影矩阵类
ParallelProjection
视角变化触发 ModifiedTime
```

当前只实现：

```text
相机保存垂直 ViewAngle
ResetCamera 用 ViewAngle 估算距离
OpenGL gluPerspective 使用相机 ViewAngle
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage19.cpp
```

它验证：

```text
vtkCamera 默认 ViewAngle 是 35 度
SetViewAngle 能保存合法值
非法 ViewAngle 会被忽略
较小 ViewAngle 会让 ResetCamera 放远相机
```

再看源码：

```text
MiniVTK/vtkCamera.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
Demo/main.cpp
```

最重要的调用链是：

```text
camera.SetViewAngle(...)
  -> renderer.ResetCamera()
  -> distance = radius / tan(viewAngle / 2)

window.Render()
  -> camera.GetViewAngle()
  -> gluPerspective(viewAngle, aspect, nearPlane, farPlane)
```
