# Stage 175 设计说明：Text Actor Lite

## 目标

Stage 175 加入一个最小屏幕文字 Actor：

```text
vtkTextActor
```

它保存文本内容、屏幕位置、颜色和字号，并作为 `vtkProp` 参与可渲染对象体系。

## 为什么这样设计

前面已经有：

```text
vtkProp
vtkScalarBarActor
```

真实 VTK 里的文字绘制涉及字体库、字形缓存、2D 坐标、DPI、对齐和背景框。Stage 175 不直接进入字体渲染，而是先提炼 text actor 最核心的状态：

```text
文本是什么
放在屏幕哪里
用什么颜色和字号
```

这样可以为后续 corner annotation、overlay 信息和调试文本打基础。

## 新增类

新增：

```text
vtkTextActor
```

核心接口：

```text
SetText(text)
GetText()
SetPosition(x, y)
GetPositionX()
GetPositionY()
SetColor(r, g, b)
GetColor()
SetFontSize(size)
GetFontSize()
```

## 方法

`vtkTextActor` 继承 `vtkProp`，内部保存：

```text
Text        文本内容
PositionX   屏幕 X 坐标
PositionY   屏幕 Y 坐标
Color       文字颜色
FontSize    字号
```

本阶段的 `Render()` 沿用 `vtkProp` 的计数行为，只证明它已经进入可渲染对象体系，不做真实字体绘制。

## 这样做的好处

- 把屏幕文字作为独立 prop 表达出来。
- 为角落注释、状态栏、调试 overlay 做准备。
- 避免在教学阶段过早引入字体渲染复杂度。
- API 很小，便于和真实 VTK 的 `vtkTextActor` 对照阅读。

## 测试覆盖

测试验证：

- 新 text actor 默认文本为空。
- 默认屏幕位置为 `(0, 0)`。
- 能保存文本内容。
- 能保存屏幕位置。
- 能保存颜色。
- 能保存字号。
- 能报告 `vtkTextActor` 类型。
- `Render()` 作为 prop 会增加 render count。

## 和前面阶段的关系

Stage 174 加入颜色条 Actor：

```text
vtkScalarBarActor -> 标量颜色说明
```

Stage 175 加入文字 Actor：

```text
vtkTextActor -> 屏幕文字说明
```

二者都属于注释类可渲染对象，后续可以一起放入 overlay renderer。

## 本阶段边界

本阶段刻意不做：

- 不做真实字体绘制。
- 不计算文本宽高。
- 不支持对齐方式。
- 不支持背景框或边框。
- 不接入 overlay renderer 绘制路径。

这些内容留给后续 stage 扩展。
