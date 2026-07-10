# Stage 20 设计说明：Parallel Projection

## 目标

Stage 20 在透视投影之外，加入最小版平行投影：

```text
vtkCamera::SetParallelProjection()
vtkCamera::GetParallelProjection()
vtkCamera::SetParallelScale()
vtkCamera::GetParallelScale()
```

并让 Win32 OpenGL 窗口根据相机状态选择：

```text
透视投影：gluPerspective(...)
平行投影：glOrtho(...)
```

## 为什么需要平行投影

透视投影会产生近大远小的效果，适合大多数 3D 场景。平行投影没有透视缩放，适合：

```text
CAD
医学切片
工程图
正交视图
需要稳定测量比例的显示
```

真实 VTK 的 `vtkCamera` 同时支持透视投影和平行投影。Stage 20 用最少代码展示这个封装思路。

## 主要设计

### `vtkCamera` 保存投影模式

`vtkCamera` 新增两个状态：

```text
ParallelProjection
ParallelScale
```

默认值是：

```text
ParallelProjection = false
ParallelScale = 1.0
```

也就是默认仍然使用透视投影，保持前面阶段的行为。

`ParallelScale` 表示平行投影下视口垂直方向的一半高度。它必须大于 0，非法值会被忽略。

### `ResetCamera()` 支持平行投影

透视投影下，`ResetCamera()` 继续使用 Stage 19 的逻辑：

```text
distance = radius / tan(viewAngle / 2)
```

平行投影下，模型大小不再随相机距离变化，所以重点不是算距离，而是算 `ParallelScale`：

```text
viewHeight = max(bounds width, bounds height in view plane)
ParallelScale = viewHeight * 0.5 * 1.2
```

这里的 `1.2` 是一个教学用 padding，让模型边缘不要贴着窗口边界。

当前相机仍然固定从 `-Y` 方向看，所以 view plane 主要使用：

```text
X 方向宽度
Z 方向高度
```

### RenderWindow 选择 OpenGL 投影调用

窗口渲染时读取相机状态：

```text
if camera.GetParallelProjection():
  glOrtho(...)
else:
  gluPerspective(...)
```

这一步是本阶段最重要的 OpenGL 封装点：同一个 `vtkCamera` API，最终会被翻译成不同的 OpenGL 投影矩阵调用。

## 这样设计的好处

- 展示 VTK 相机如何把“投影模式”封装成对象状态。
- 清楚对比 `gluPerspective` 和 `glOrtho` 两条路径。
- 让 `ResetCamera()` 开始区分透视和平行投影。
- Demo 可以直接观察无透视缩放的显示效果。
- 20 个阶段到这里形成一个较完整的原生 VTK 独立 3D 窗口学习框架。

## 做了哪些简化

Stage 20 暂时不实现：

```text
任意相机方向下的精确 view plane 尺寸
窗口宽高比对 ParallelScale 的完整修正
平行投影下的交互差异
显式投影矩阵对象
左右上下裁剪面缓存
真实 VTK 的完整 Camera API
```

当前只实现：

```text
相机保存平行投影开关
相机保存 ParallelScale
ResetCamera 根据 bounds 更新 ParallelScale
RenderWindow 在 glOrtho 和 gluPerspective 之间切换
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage20.cpp
```

它验证：

```text
默认是透视投影
可以开启平行投影
ParallelScale 能保存合法值
非法 ParallelScale 会被忽略
ResetCamera 会根据 bounds 更新 ParallelScale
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
camera.SetParallelProjection(true)
  -> renderer.ResetCamera()
  -> camera.SetParallelScale(...)

window.Render()
  -> camera.GetParallelProjection()
  -> true:  glOrtho(...)
  -> false: gluPerspective(...)
```
