# Stage 179 设计说明：Interaction Debug Trace

## 目标

Stage 179 加入一个最小交互调试记录器：

```text
vtkInteractionDebugTrace
```

它记录鼠标事件、键盘事件、事件坐标、按键值和最终处理目标，用来观察 interactor、style、widget 之间的事件流。

## 为什么这样设计

真实 VTK 的交互链路比较长：

```text
平台窗口消息 -> RenderWindowInteractor -> InteractorStyle -> Widget -> Representation
```

如果直接阅读真实源码，很容易被 Win32 消息、observer、优先级和状态机混在一起。本阶段先建立一个独立 trace 对象，只回答一个问题：

```text
一次交互事件是什么，去了哪里处理？
```

## 新增类

新增：

```text
vtkInteractionDebugTrace
```

核心接口：

```text
RecordMouseEvent(name, x, y, target)
RecordKeyEvent(name, key, target)
GetNumberOfEvents()
GetEventName(index)
GetEventX(index)
GetEventY(index)
GetEventKey(index)
GetEventTarget(index)
BuildSummary()
Clear()
```

## 方法

内部用一个小结构保存事件：

```text
Name
X
Y
Key
Target
```

鼠标事件保存坐标，键盘事件保存按键。`BuildSummary()` 把事件列表输出成可读文本，例如：

```text
MouseMove vtkBoxWidget (14,25)
KeyPress vtkInteractorStyleTrackballCamera key=r
```

## 这样做的好处

- 不侵入现有 interactor router，也能先观察事件语义。
- 把“事件发生”和“事件由谁处理”显式记录下来。
- 为后续把 trace 接入真实路由器、logger 或调试窗口做准备。
- 测试可以直接验证事件数量、坐标、按键、目标和摘要文本。

## 测试覆盖

测试验证：

- 新 trace 初始为空。
- 能记录鼠标事件和键盘事件。
- 能按顺序读取事件名称。
- 能保存鼠标 x/y 坐标。
- 能保存键盘按键。
- 能保存处理目标名称。
- `BuildSummary()` 包含可读事件记录。
- `Clear()` 会清空历史。

## 和前面阶段的关系

Stage 47：

```text
vtkInteractorEventRouter -> 把事件路由给 style 或 widget
```

Stage 167-169：

```text
rubber band / trackball actor / style switch -> 多种交互 style
```

Stage 179：

```text
vtkInteractionDebugTrace -> 记录事件流，帮助阅读交互链路
```

## 本阶段边界

本阶段刻意不做：

- 不自动接入 `vtkInteractorEventRouter`。
- 不记录 observer 优先级。
- 不保存时间戳。
- 不输出 JSON 或图结构。
- 不做 GUI 调试面板。

这些内容可以在后续 stage 继续扩展。
