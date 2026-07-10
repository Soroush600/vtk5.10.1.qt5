# Stage 2 设计说明：原生交互和 Trackball Camera

## 目标

Stage 2 在 Stage 1 的渲染链路基础上，加入一个最小交互层：

```text
Win32 鼠标消息
  -> vtkWin32OpenGLRenderWindow
  -> vtkInteractorStyleTrackballCamera
  -> vtkCamera
  -> 重新 Render
```

Stage 2 和 Stage 1 是两个独立目录。Stage 2 复制了 Stage 1 的代码，而不是共享同一份源码。这样做是为了方便直接对比：哪些代码是纯渲染，哪些代码是为了交互新增的。

## 为什么这样设计

真实 VTK 的交互系统比较复杂，因为它要支持：

```text
多种平台事件
多种 interactor style
timer
widget
observer/command 回调
多平台 interactor
```

Stage 2 只保留理解交互思想所需的最小部分：

- Windows 产生鼠标消息。
- RenderWindow 把平台消息转换成 VTK 风格的交互方法。
- InteractorStyle 决定鼠标输入代表什么操作。
- Camera 保存观察视角状态。
- Camera 改变后重新渲染场景。

这个设计体现了 VTK 里的一个重要思想：**平台输入和相机行为分离**。

RenderWindow 负责接收 Win32 消息，但它不直接决定“鼠标拖动意味着什么”。真正的交互行为由 `vtkInteractorStyleTrackballCamera` 决定。

## 主要类

### `vtkCamera`

保存一个简化的环绕相机状态：

```text
azimuth
elevation
distance
```

支持的方法：

```text
Azimuth(degrees)
Elevation(degrees)
Dolly(factor)
```

真实 VTK 的 Camera 会保存位置、焦点、view up、裁剪范围、投影方式和变换矩阵。这里为了学习交互链路，只保留环绕观察所需的状态。

### `vtkInteractorStyleTrackballCamera`

负责把鼠标动作转换成相机变化：

```text
左键拖动   -> 修改 azimuth/elevation
滚轮向前   -> dolly in
滚轮向后   -> dolly out
```

它体现了 VTK 的交互分层：原始输入事件不直接等于相机操作，中间由 interactor style 解释。

### `vtkWin32OpenGLRenderWindow`

Stage 2 里这个类有两个职责：

- 管理 Win32 窗口和 OpenGL context。
- 把 Win32 消息转换成 interactor style 调用。

主要消息映射：

```text
WM_LBUTTONDOWN -> OnLeftButtonDown
WM_LBUTTONUP   -> OnLeftButtonUp
WM_MOUSEMOVE   -> OnMouseMove
WM_MOUSEWHEEL  -> OnMouseWheelForward/Backward
WM_PAINT       -> Render
```

鼠标移动或滚轮事件改变相机后，窗口会立即调用 `Render()`，所以视角变化可以马上显示出来。

### 原有渲染类

这些类和 Stage 1 的角色基本一致：

```text
vtkSphereSource
vtkPolyData
vtkPolyDataMapper
vtkActor
vtkRenderer
```

主要区别是：Stage 2 的 `vtkRenderer` 增加了一个 active camera。

## 这样设计的好处

- Stage 1 和 Stage 2 可以直接对比，不需要追踪共享源码。
- 事件流很短，容易读懂。
- Win32 平台输入代码集中在 RenderWindow。
- 相机行为集中在 InteractorStyle。
- 渲染仍然走 Mapper/Actor/Renderer 链路，不破坏 Stage 1 的结构。
- 可以直观看到 VTK 为什么要区分 RenderWindow、Interactor、InteractorStyle、Renderer 和 Camera。

## 使用的方法

- **独立阶段复制**：Stage 2 不包含 Stage 1 的头文件，便于学习对比。
- **事件翻译**：把 Win32 消息转换成语义化交互方法。
- **简化 trackball**：鼠标位移直接修改 azimuth 和 elevation。
- **Camera 保存视角状态**：Renderer 通过 Camera 决定观察位置。
- **即时重绘**：输入事件改变 Camera 后立即调用 `Render()`。
- **单一交互模式**：只保留左键旋转和滚轮缩放。

## 推荐阅读顺序

先看：

```text
Demo/main.cpp
```

再看新增的交互类：

```text
vtkCamera.h
vtkInteractorStyleTrackballCamera.h
vtkWin32OpenGLRenderWindow.h
```

然后和 Stage 1 对比：

```text
vtkRenderer.h
vtkPolyDataMapper.h
```

最重要的调用链是：

```text
WM_MOUSEMOVE
  -> vtkInteractorStyleTrackballCamera::OnMouseMove()
  -> vtkCamera::Azimuth()/Elevation()
  -> vtkWin32OpenGLRenderWindow::Render()
  -> gluLookAt(...)
```

