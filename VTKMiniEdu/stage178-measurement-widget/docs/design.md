# Stage 178 设计说明：Measurement Widget

## 目标

Stage 178 加入一个最小距离测量 widget：

```text
vtkMeasurementWidget
```

它保存两个世界坐标端点，计算两点距离，并用一个 `vtkTextActor` 表示测量标签。

## 为什么这样设计

真实 VTK 的测量工具通常包含 handle widget、线段 representation、屏幕标注、拾取和交互状态。为了保持本阶段源码可读，先只保留测量工具的核心状态：

```text
Point1 + Point2 -> Distance -> LabelActor
```

这样可以清楚看到 widget 如何把交互数据转成可显示的注释信息。

## 新增类

新增：

```text
vtkMeasurementWidget
```

核心接口：

```text
SetPoint1(x, y, z)
SetPoint2(x, y, z)
GetPoint1()
GetPoint2()
MovePoint1(x, y, z)
MovePoint2(x, y, z)
GetDistance()
GetLabelActor()
```

## 方法

`vtkMeasurementWidget` 内部保存：

```text
vtkVec3 Point1
vtkVec3 Point2
vtkTextActor LabelActor
```

每次端点改变时都会调用 `UpdateLabel()`：

```text
Distance = length(Point2 - Point1)
LabelActor.Text = distance with two decimals
LabelActor.Position = midpoint(Point1, Point2)
```

本阶段把中点的 x/y 直接作为教学版屏幕位置，暂不做真实 world-to-display 投影。

## 这样做的好处

- 把测量状态、距离计算和文字显示关系压缩到一个短类里。
- 复用 `vtkTextActor`，让测量结果可以作为 overlay 注释继续扩展。
- 为后续加入 handle、picker、display 坐标转换和真实线段绘制打基础。
- 测试可以直接验证端点变化是否同步更新距离和标签。

## 测试覆盖

测试验证：

- 新测量对象距离为 0。
- 能保存两个端点。
- `(0,0,0)` 到 `(3,4,0)` 的距离为 5。
- 标签 actor 存在，并显示 `5.00`。
- 标签位置使用两端点中点。
- 移动第二个端点后，距离会更新。

## 和前面阶段的关系

Stage 171：

```text
vtkHandleWidget -> 一个可拖动控制点
```

Stage 175：

```text
vtkTextActor -> 屏幕文字标签
```

Stage 178：

```text
vtkMeasurementWidget -> 两个端点 + 距离标签
```

后续可以把 handle widget 接入两个端点，让测量工具真正响应鼠标拖动。

## 本阶段边界

本阶段刻意不做：

- 不画真实测量线段。
- 不做端点 handle 的命中测试。
- 不把世界坐标投影到 display 坐标。
- 不支持单位系统。
- 不处理 2D/3D 多种 representation。

这些内容留给后续 stage 继续拆解。
