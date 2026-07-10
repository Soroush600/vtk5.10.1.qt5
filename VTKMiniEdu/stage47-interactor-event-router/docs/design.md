# Stage 47 设计说明：Interactor Event Router

## 目标

Stage 47 新增一个事件路由对象：

```text
vtkInteractorEventRouter
```

它把平台窗口消息转换成 MiniVTK 内部交互事件，再分发给 `vtkInteractorStyleTrackballCamera`。

## 为什么需要这个阶段

前面阶段中，Win32 窗口过程直接调用交互样式：

```text
WM_LBUTTONDOWN -> OnLeftButtonDown()
WM_MOUSEMOVE   -> OnMouseMove()
WM_MOUSEWHEEL  -> OnMouseWheelForward/Backward()
```

这种方式简单，但平台代码和交互逻辑耦合很紧。真实 VTK 的 interactor 会把系统事件先转换成 VTK 事件，再交给 interactor style、widget、observer 处理。

Stage 47 做一个极简版本，先建立三层结构：

```text
Win32 message
  -> vtkInteractorEventRouter
    -> vtkInteractorStyleTrackballCamera
```

## 主要设计

### `vtkInteractorEventRouter`

新增文件：

```text
MiniVTK/vtkInteractorEventRouter.h
```

核心接口：

```text
SetInteractorStyle()
RouteMouseButton()
RouteMouseMove()
RouteMouseWheel()
GetLastEventType()
```

事件类型用枚举表示：

```text
LeftButtonPress
LeftButtonRelease
MouseMove
MouseWheelForward
MouseWheelBackward
```

### Win32 窗口接入

`vtkWin32OpenGLRenderWindow` 仍然接收 Win32 消息，但不再直接调用 style，而是调用：

```text
EventRouter.RouteMouseButton(...)
EventRouter.RouteMouseMove(...)
EventRouter.RouteMouseWheel(...)
```

这样平台层只负责翻译消息，不负责具体相机交互。

## 这样设计的好处

- 分离平台消息和 VTK 风格交互事件。
- 后续 widget 可以插入事件路由层，而不改 Win32 消息处理。
- 测试可以直接构造事件路由器，不需要真实窗口。
- `GetLastEventType()` 提供最小调试入口，方便观察事件流。

## 做了哪些简化

Stage 47 暂时不实现：

```text
键盘事件
右键/中键事件
鼠标位置状态对象
事件优先级
observer 广播
widget 抢占事件
跨平台 interactor
```

当前只实现：

```text
左键按下/释放
鼠标移动
滚轮前后
最后一次事件类型记录
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage47.cpp
```

它验证：

```text
滚轮事件能触发相机 dolly
左键拖拽事件能触发相机旋转
路由器会记录最后一次事件类型
```

再看源码：

```text
MiniVTK/vtkInteractorEventRouter.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
MiniVTK/vtkInteractorStyleTrackballCamera.h
```

这一阶段的重点是理解 VTK interactor 为什么不是让窗口过程直接操作 camera，而是通过事件对象和 style 做中间层。
