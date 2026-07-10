# Stage 176 设计说明：Corner Annotation

## 目标

Stage 176 加入一个最小角落注释对象：

```text
vtkCornerAnnotation
```

它内部持有四个 `vtkTextActor`，分别表示窗口左下、右下、左上、右上四个角落的文字。

## 为什么这样设计

Stage 175 已经加入：

```text
vtkTextActor
```

很多 VTK 示例会在渲染窗口角落显示调试信息、文件名、帧号、相机状态或交互提示。真实 VTK 的 `vtkCornerAnnotation` 还会处理文字对齐、替换变量和布局。Stage 176 先保留最核心结构：

```text
四个角 -> 四个 TextActor
窗口尺寸 + margin -> 四个屏幕位置
```

## 新增类

新增：

```text
vtkCornerAnnotation
```

核心接口：

```text
SetText(corner, text)
GetText(corner)
GetTextActor(corner)
SetMargin(margin)
GetMargin()
UpdateTextPositions(width, height)
GetNumberOfCorners()
```

角落枚举：

```text
LowerLeft
LowerRight
UpperLeft
UpperRight
```

## 方法

`vtkCornerAnnotation` 继承 `vtkProp`，内部保存：

```text
Margin
TextActors[4]
```

`UpdateTextPositions(width, height)` 按 margin 计算四个位置：

```text
LowerLeft  -> (margin, margin)
LowerRight -> (width - margin, margin)
UpperLeft  -> (margin, height - margin)
UpperRight -> (width - margin, height - margin)
```

`Render()` 会先标记自己被渲染，再依次调用四个子 `vtkTextActor::Render()`。

## 这样做的好处

- 复用 `vtkTextActor`，不重复保存文字状态。
- 把“角落布局”从普通 text actor 中分离出来。
- 为 overlay 调试信息和应用状态显示做准备。
- 测试可以直接验证四角位置和子 actor 渲染次数。

## 测试覆盖

测试验证：

- corner annotation 暴露四个角。
- 能保存左下和右上等角落文字。
- margin 会影响四角位置。
- 根据窗口宽高计算四角屏幕坐标。
- `Render()` 会增加自身 render count。
- `Render()` 会转发到子 text actor。

## 和前面阶段的关系

Stage 175：

```text
vtkTextActor -> 单个屏幕文字
```

Stage 176：

```text
vtkCornerAnnotation -> 四个屏幕角落的文字集合
```

后续 stage 可以继续加入相机方向 widget、测量 widget 和 overlay 调试信息。

## 本阶段边界

本阶段刻意不做：

- 不计算真实文本宽度。
- 不做右对齐或上对齐修正。
- 不支持变量替换。
- 不支持多行布局。
- 不接入真实字体绘制。

这些内容留给后续 stage 扩展。
