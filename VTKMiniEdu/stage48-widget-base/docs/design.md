# Stage 48 设计说明：Widget Base

## 目标

Stage 48 新增一个最小 widget 基类：

```text
vtkWidget
```

它可以接收 interactor event router 发来的鼠标事件，并决定是否消费事件。

## 为什么需要这个阶段

Stage 47 已经把平台消息和 interactor style 分开：

```text
Win32 message -> vtkInteractorEventRouter -> vtkInteractorStyleTrackballCamera
```

但真实 VTK 中，交互事件不只会给 camera style。Widget 也需要参与事件流，例如：

```text
拖动 box widget
点击 orientation marker
移动裁剪平面
调整测量工具
```

这些 widget 往往需要优先处理鼠标事件。如果 widget 已经消费事件，camera style 就不应该再旋转相机。Stage 48 先建立这个最小事件消费机制。

## 主要设计

### `vtkWidget`

新增文件：

```text
MiniVTK/vtkWidget.h
```

核心接口：

```text
SetEnabled()
GetEnabled()
SetConsumeEvents()
GetConsumeEvents()
HandleEvent()
GetHandledEventCount()
```

`HandleEvent()` 的返回值表示：

```text
true  = 事件已被 widget 消费，路由器停止继续分发
false = widget 未消费事件，路由器继续交给 interactor style
```

### `vtkInteractorEventRouter` 接入 widget

路由器新增：

```text
SetWidget()
GetWidget()
```

事件分发顺序变为：

```text
widget first
style second
```

也就是：

```text
if widget.HandleEvent(...) == true:
  return
style.On...
```

## 这样设计的好处

- 建立 VTK widget 的基本位置：它是交互事件流中的优先处理者。
- camera style 不需要知道 widget 是否存在。
- widget 可以选择只观察事件，也可以消费事件。
- 测试不需要真实窗口，只验证事件分发和消费语义。

## 做了哪些简化

Stage 48 暂时不实现：

```text
多个 widget
widget 优先级
widget representation
拾取 handle
widget 状态机
observer 事件广播
```

当前只实现：

```text
一个 widget 指针
enabled 开关
consume events 开关
事件计数
路由器优先分发给 widget
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage48.cpp
```

它验证：

```text
启用 widget 后能收到鼠标事件
widget 消费事件时 camera style 不再响应
禁用 widget 后不会处理事件
```

再看源码：

```text
MiniVTK/vtkWidget.h
MiniVTK/vtkInteractorEventRouter.h
```

这一阶段的关键是理解：VTK widget 不是单纯的 actor，而是参与 interactor 事件分发的交互对象。
