# Stage 161 设计说明：Area Picker

## 目标

Stage 161 加入一个屏幕矩形框选器：

```text
vtkAreaPicker
```

它保存一个屏幕矩形区域，并把落在区域内的 actor 记录为被框选对象。

## 为什么这样设计

前面已经有：

```text
vtkPicker              单点射线拾取
vtkHardwareSelector    屏幕区域和 id buffer 的基础
```

Stage 161 先补“屏幕矩形框选”的最小抽象。它暂时不把屏幕矩形投影成三维视锥，也不做真实渲染选择，而是先把区域、命中测试和选择结果列表三个职责拆出来。

## 新增类

新增：

```text
vtkAreaPicker
```

核心接口：

```text
SetArea(x, y, width, height)
HasArea()
ContainsScreenPoint(x, y)
AddActorIfInside(actor, x, y)
GetNumberOfPickedActors()
GetPickedActor(index)
ClearSelection()
```

## 这样做的好处

- 先把框选的屏幕空间语义讲清楚，再进入后续三维视锥选择。
- 选择结果保存为 actor 列表，和 VTK 中 picker 保存 pick result 的思路一致。
- 不依赖 OpenGL 或窗口消息，测试可以直接验证矩形边界和选择列表。
- 后续可以自然扩展到 rubber-band interactor style 和 selection object。

## 方法

本阶段采用屏幕空间矩形判断：

```text
x >= x0 && x <= x1
y >= y0 && y <= y1
```

只要 actor 对应的屏幕点落在区域内，就加入 `PickedActors`。

## 测试覆盖

测试验证：

- 新 picker 默认没有有效区域。
- 非法宽高会被拒绝。
- 合法矩形会被保存。
- 矩形包含最小和最大边界点。
- 矩形外点会被拒绝。
- 区域内 actor 会进入选择列表。
- 区域外 actor 不会进入选择列表。
- `ClearSelection()` 会清空选择结果。

## 和前面阶段的关系

Stage 88 引入基础 picker。

Stage 132-133 引入 selection pass 和 hardware selector。

Stage 161 把选择从单点扩展到屏幕矩形。

学习路径是：

```text
先能点选
再能框选屏幕区域
再把屏幕区域提升为三维选择体
```

## 本阶段边界

本阶段刻意不做：

- 不从 renderer 自动投影 actor。
- 不生成世界空间 frustum。
- 不做 cell/point 粒度选择。
- 不处理 modifier key 或鼠标拖拽事件。
- 不改变 `vtkHardwareSelector`。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
