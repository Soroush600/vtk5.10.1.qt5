# Stage 170 设计说明：Widget Representation

## 目标

Stage 170 加入一个最小的 widget 显示表示对象：

```text
vtkWidgetRepresentation
```

它把 widget 的显示状态从交互逻辑对象中拆出来。

## 为什么这样设计

前面阶段的 `vtkBoxWidget` 同时保存：

```text
交互状态：Dragging、LastX、LastY
显示状态：Bounds、Translation
```

真实 VTK 的 widget 通常会区分“交互控制对象”和“representation”。控制对象负责解释事件，representation 负责保存可显示的数据和几何状态。Stage 170 先用一个很薄的类表达这个边界。

## 新增类

新增：

```text
vtkWidgetRepresentation
```

核心接口：

```text
SetVisibility(value)
GetVisibility()
SetBounds(xmin, xmax, ymin, ymax, zmin, zmax)
GetBounds()
Translate(x, y, z)
GetTranslation()
```

同时让 `vtkBoxWidget` 支持：

```text
SetRepresentation(representation)
GetRepresentation()
```

## 方法

`vtkWidgetRepresentation` 保存三类最小数据：

```text
Visibility    是否可见
Bounds        显示范围
Translation   显示平移量
```

`vtkBoxWidget` 仍然保留自身的拖动状态，但在鼠标拖动时，如果绑定了 representation，会同步调用：

```text
Representation->Translate(dx, dy, 0)
```

这样可以保持旧行为不变，同时引入新的职责边界。

## 这样做的好处

- 让 widget 的“事件解释”和“显示数据”开始分离。
- 后续可以给同一个 widget 换不同 representation。
- 测试可以直接检查 representation 状态，不依赖真实渲染。
- 为 handle widget、plane widget 和 box representation 打基础。

## 测试覆盖

测试验证：

- representation 默认可见。
- representation 能保存 bounds。
- representation 能累积 translation。
- `vtkBoxWidget` 能保存 representation 指针。
- `vtkBoxWidget` 拖动时会同步移动 representation。

## 和前面阶段的关系

Stage 48 加入 `vtkWidget` 基类。

Stage 49 加入 `vtkBoxWidget`，先把交互和显示状态放在一个对象里。

Stage 170 开始拆分：

```text
vtkBoxWidget            负责处理输入事件
vtkWidgetRepresentation 负责保存显示状态
```

## 本阶段边界

本阶段刻意不做：

- 不渲染 representation。
- 不做多种 representation 子类。
- 不把 bounds 自动转换成线框几何。
- 不移除 `vtkBoxWidget` 旧的 Translation 字段。
- 不实现 VTK 完整 widget/representation 继承体系。

这些内容留给后续 stage 扩展。
