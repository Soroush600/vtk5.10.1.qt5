# Stage 18 设计说明：Clipping Range

## 目标

Stage 18 在 Stage 17 的 `ResetCamera()` 基础上，引入相机裁剪范围：

```text
vtkCamera::SetClippingRange()
vtkCamera::GetClippingRange()
vtkRenderer::ResetCameraClippingRange()
```

并让 Win32 OpenGL 窗口在设置投影矩阵时使用相机中的 near/far：

```text
gluPerspective(viewAngle, aspect, nearPlane, farPlane)
```

## 为什么需要裁剪范围

OpenGL 的透视投影需要近裁剪面和远裁剪面。只有位于这两个平面之间的几何体才会被绘制。

如果范围太小：

```text
模型可能被裁掉
```

如果范围太大：

```text
深度缓冲精度会变差
远近表面更容易出现深度冲突
```

真实 VTK 会根据场景 bounds 和相机位置自动估算合适的裁剪范围。Stage 18 实现一个最小可读版本。

## 主要设计

### `vtkCamera` 保存裁剪范围

`vtkCamera` 新增两个成员：

```text
ClippingNear
ClippingFar
```

默认值是：

```text
near = 0.1
far = 100.0
```

并提供：

```text
SetClippingRange(near, far)
GetClippingRange(near, far)
```

`SetClippingRange()` 会拒绝无效范围：

```text
near 必须大于 0
far 必须大于 near
```

### `vtkRenderer::ResetCameraClippingRange()`

Renderer 负责根据当前场景和相机来估算裁剪范围。

实现流程是：

```text
bounds = ComputeVisiblePropBounds()
position = camera.GetPosition()
direction = normalize(camera.FocalPoint - position)
枚举 bounds 的 8 个角点
把每个角点投影到相机视线方向
得到最小距离和最大距离
根据 bounds 尺寸增加 padding
写回 camera.SetClippingRange(near, far)
```

这里的“投影到相机视线方向”本质是点积：

```text
distance = dot(corner - cameraPosition, viewDirection)
```

它表示角点沿着相机观察方向离相机有多远。

### `vtkWin32OpenGLRenderWindow` 使用相机裁剪范围

上一阶段窗口里还是硬编码：

```text
gluPerspective(35.0, aspect, 0.1, 100.0)
```

Stage 18 改为：

```text
camera->GetClippingRange(nearPlane, farPlane)
gluPerspective(35.0, aspect, nearPlane, farPlane)
```

这一步很重要，因为它展示了 VTK 风格封装的一条典型路径：

```text
用户操作 vtkCamera
Renderer/Window 读取相机状态
最终转换成 OpenGL 调用
```

## 这样设计的好处

- 把 OpenGL 投影矩阵里的 near/far 从硬编码提炼成相机状态。
- 展示 Renderer 如何根据场景 bounds 自动更新相机参数。
- 继续复用 Stage 16 的 bounds 和 Stage 17 的 ResetCamera。
- 代码短，可以清楚看到 VTK 对 OpenGL 参数的封装方式。
- 为后续投影矩阵、ViewAngle、ParallelProjection 打基础。

## 做了哪些简化

Stage 18 暂时不实现：

```text
真实 VTK 的复杂裁剪范围算法
根据窗口比例修正范围
根据 view angle 精确计算可见范围
多 Renderer 裁剪策略
用户自定义裁剪面
ResetCameraClippingRange(bounds)
```

当前只实现：

```text
相机保存 near/far
Renderer 根据 Actor bounds 估算 near/far
OpenGL gluPerspective 使用相机 near/far
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage18.cpp
```

它验证：

```text
ResetCameraClippingRange 会更新相机 near/far
near 保持正数
far 大于 near
裁剪范围覆盖 bounds 前后
```

再看源码：

```text
MiniVTK/vtkCamera.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

最重要的调用链是：

```text
renderer.ResetCameraClippingRange()
  -> renderer.ComputeVisiblePropBounds()
  -> camera.GetPosition()
  -> camera.GetFocalPoint()
  -> camera.SetClippingRange(...)

window.Render()
  -> camera.GetClippingRange(...)
  -> gluPerspective(..., nearPlane, farPlane)
```
