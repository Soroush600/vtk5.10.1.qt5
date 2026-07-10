# Stage 180 设计说明：Interaction Overview

## 目标

Stage 180 加入一个交互系统总览对象：

```text
vtkInteractionOverview
```

它用结构化文本总结 MiniVTK 交互链路中的五个层次：

```text
RenderWindowInteractor
InteractorStyle
Widget
Representation
Selection
```

## 为什么这样设计

Stage 161-179 已经逐步加入拾取、选择、框选、actor 拖动、style switch、widget representation、handle、plane、测量、注释和交互 trace。到这里需要一个收束点，把这些类之间的职责关系讲清楚。

本阶段不增加新的交互行为，而是把“交互系统如何分层”固化成一个可以测试的概览对象。

## 新增类

新增：

```text
vtkInteractionOverview
```

核心接口：

```text
GetNumberOfLayers()
GetLayerName(index)
GetLayerRole(index)
BuildSummary()
```

## 方法

内部保存五个层次：

```text
RenderWindowInteractor -> 接收平台窗口消息
InteractorStyle        -> 把事件解释成相机/对象操作
Widget                 -> 优先处理特定交互工具
Representation         -> 保存 widget 的可见表现
Selection              -> 保存拾取/框选结果
```

`BuildSummary()` 输出一段中文说明，并保留清晰的链路：

```text
RenderWindowInteractor -> InteractorStyle -> Widget -> Representation -> Selection
```

## 这样做的好处

- 把 161-179 的交互相关 stage 收束成一张可读地图。
- 用测试保证概览对象包含关键层次和中文职责说明。
- 为后续源码阅读工具、调试面板或文档生成做准备。
- 不增加复杂行为，避免在总结 stage 中扩大实现范围。

## 测试覆盖

测试验证：

- 概览包含五个交互层次。
- 层次顺序从 interactor 到 selection。
- widget 层说明包含中文“优先处理”。
- summary 中包含 `InteractorStyle -> Widget`。
- summary 中包含 `Selection`。

## 和前面阶段的关系

Stage 161-166：

```text
拾取、frustum、selection node、selection object、highlight mapper
```

Stage 167-173：

```text
rubber band、trackball actor、style switch、widget representation、handle、plane、clip connector
```

Stage 174-179：

```text
scalar bar、text、corner annotation、orientation、measurement、interaction trace
```

Stage 180：

```text
vtkInteractionOverview -> 总结交互链路和职责边界
```

## 本阶段边界

本阶段刻意不做：

- 不新增事件路由行为。
- 不新增真实 GUI 面板。
- 不自动扫描类关系。
- 不生成图像或 DOT 文件。
- 不修改前面 widget/style 的实现。

这些内容可以在后续 stage 作为源码阅读和调试工具继续发展。
