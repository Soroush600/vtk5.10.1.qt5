# Stage 174 设计说明：Scalar Bar Actor

## 目标

Stage 174 加入一个最小颜色条 Actor：

```text
vtkScalarBarActor
```

它绑定 `vtkLookupTable`，保存标题、标签数量，并把 lookup table 采样为一组颜色段。

## 为什么这样设计

前面已经有：

```text
vtkLookupTable
vtkProp
```

真实 VTK 中的 scalar bar 是一个 2D 注释类 prop，用来把标量颜色映射规则显示给用户。完整实现涉及文字布局、2D 绘制、tick、label、viewport 坐标等。Stage 174 先只提炼最核心的数据职责：

```text
LookupTable -> 颜色条色段
```

这样源码保持很小，但已经能看出颜色条 Actor 和 LUT 的关系。

## 新增类

新增：

```text
vtkScalarBarActor
```

核心接口：

```text
SetLookupTable(lut)
GetLookupTable()
SetTitle(title)
GetTitle()
SetNumberOfLabels(count)
GetNumberOfLabels()
BuildColorSegments(count)
GetNumberOfColorSegments()
GetColorSegment(index)
GetColorSegmentValue(index)
```

## 方法

`BuildColorSegments(count)` 会：

```text
读取 LUT table range
在 range 内等间距采样 count 个标量值
调用 LUT.MapValue(value)
保存 value 和 color
```

`vtkScalarBarActor` 继承 `vtkProp`，因此可以作为可渲染对象参与场景结构；本阶段的 `Render()` 仍沿用 `vtkProp` 的计数行为。

## 这样做的好处

- 明确颜色条和 lookup table 的依赖关系。
- 不把颜色条逻辑塞进 mapper。
- 先表达数据结构，再把真实绘制留给后续阶段。
- 测试可以直接验证颜色段采样结果。

## 测试覆盖

测试验证：

- 新 scalar bar 默认没有颜色段。
- 能保存 lookup table 指针。
- 能保存标题。
- 能保存标签数量。
- 能按请求数量生成颜色段。
- 第一个颜色段对应 LUT range 最小值。
- 最后一个颜色段对应 LUT range 最大值。
- `Render()` 作为 prop 会增加 render count。

## 和前面阶段的关系

Stage 34 加入 `vtkLookupTable`：

```text
scalar value -> color
```

Stage 174 加入 `vtkScalarBarActor`：

```text
lookup table -> 可显示的颜色条数据
```

这一步开始进入注释类 Actor。

## 本阶段边界

本阶段刻意不做：

- 不绘制 2D 颜色条。
- 不计算文字尺寸。
- 不生成 tick label 文本。
- 不支持横向/纵向布局。
- 不接入 renderer overlay 层。

这些内容留给后续 stage 扩展。
