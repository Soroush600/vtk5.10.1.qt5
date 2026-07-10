# Stage 17 设计说明：ResetCamera

## 目标

Stage 17 在 Stage 16 的 bounds 基础上，实现一个最小版：

```text
vtkRenderer::ResetCamera()
```

它做的事情是：

```text
计算 Renderer 中所有 Actor 的世界坐标 bounds
把相机焦点放到 bounds 中心
根据 bounds 大小把相机移动到合适距离
重置 ViewUp 为 Z 轴向上
```

## 为什么接在 Bounding Box 后面

`ResetCamera()` 是理解 VTK 渲染封装时很关键的一个入口。用户不一定知道模型在哪里、模型有多大，但希望调用一个函数后就能看到整个场景。

这件事依赖上一阶段的能力：

```text
vtkPolyData::GetBounds()
vtkActor::GetBounds()
vtkRenderer::ComputeVisiblePropBounds()
```

没有 bounds，Renderer 就不知道场景中心在哪里，也不知道相机应该离场景多远。

## 主要设计

### `vtkRenderer::ResetCamera()`

本阶段把 `ResetCamera()` 放在 `vtkRenderer` 里，因为 Renderer 拥有：

```text
Actor 列表
ActiveCamera
ComputeVisiblePropBounds()
```

实现流程是：

```text
bounds = ComputeVisiblePropBounds()
如果 bounds 无效，直接返回
center = bounds.GetCenter()
diagonal = bounds.GetMax() - bounds.GetMin()
radius = length(diagonal) * 0.5
distance = radius * 3.0
camera.FocalPoint = center
camera.Position = center + (0, -distance, 0)
camera.ViewUp = (0, 0, 1)
```

这个算法故意很直观：先找场景中心，再沿固定方向把相机后退。

### 为什么使用对角线半径

包围盒有宽、高、深三个尺寸。直接选某一个轴可能会漏掉长条形模型。用对角线长度的一半作为近似半径，可以得到一个和整体尺寸相关的距离。

当前使用：

```text
distance = radius * 3.0
```

这不是严格的透视投影公式，只是一个教学用的安全距离，让模型大概率进入视野。

### 为什么固定从 `-Y` 方向看

真实 VTK 会考虑相机已有方向、视角、裁剪范围、窗口比例等因素。Stage 17 暂时不引入这些复杂性，而是固定：

```text
Position = (center.x, center.y - distance, center.z)
ViewUp = (0, 0, 1)
```

这样读源码时可以把注意力集中在：

```text
Renderer 如何根据场景 bounds 改写 Camera
```

而不是陷入完整相机数学。

## 这样设计的好处

- 直接复用 Stage 16 的 bounds，展示阶段之间的自然衔接。
- 让 Renderer、Actor、PolyData、Camera 的职责关系更清楚。
- 算法短，容易单步调试。
- 为后续裁剪范围、投影矩阵、窗口比例适配留下位置。
- Demo 中可以不手工猜相机位置，更接近真实 VTK 的使用方式。

## 做了哪些简化

Stage 17 暂时不实现：

```text
视角 ViewAngle
窗口宽高比
透视投影矩阵
近平面和远平面裁剪范围
沿当前相机方向 reset
ResetCameraClippingRange()
多 Renderer 情况
空场景默认相机策略
```

当前只实现：

```text
根据可见 Actor bounds 计算中心
按 bounds 对角线估算相机距离
固定从 -Y 方向观察
固定 Z 轴为 ViewUp
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage17.cpp
```

它验证：

```text
ResetCamera 会把焦点放到场景 bounds 中心
ResetCamera 会把相机放到 bounds 前方
ResetCamera 会让相机距离足够覆盖 bounds
```

再看源码：

```text
MiniVTK/vtkRenderer.h
MiniVTK/vtkBoundingBox.h
MiniVTK/vtkActor.h
MiniVTK/vtkCamera.h
Demo/main.cpp
```

最重要的调用链是：

```text
renderer.ResetCamera()
  -> renderer.ComputeVisiblePropBounds()
  -> actor.GetBounds()
  -> polyData.GetBounds()
  -> bounds.GetCenter()
  -> camera.SetFocalPoint(...)
  -> camera.SetPosition(...)
```
