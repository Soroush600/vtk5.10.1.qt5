# Stage 171 设计说明：Handle Widget

## 目标

Stage 171 加入一个最小控制点 widget：

```text
vtkHandleWidget
```

它保存一个三维位置，并把鼠标拖动转换为这个位置的 XY 平移。

## 为什么这样设计

前面已经有：

```text
vtkWidget
vtkWidgetRepresentation
vtkBoxWidget
```

Stage 170 刚把 widget 的显示状态拆到 representation 中。Stage 171 在这个基础上加入更小粒度的交互对象：handle。真实 VTK 中很多 widget 都由多个 handle 组成，例如平面 widget、裁剪 widget、距离测量 widget 等。

本阶段先只实现一个独立 handle，方便看清它的基本职责：

```text
保存位置
响应鼠标拖动
同步移动 representation
```

## 新增类

新增：

```text
vtkHandleWidget
```

核心接口：

```text
SetPosition(x, y, z)
GetPosition()
GetDragging()
SetRepresentation(representation)
GetRepresentation()
HandleEvent(eventType, x, y)
```

## 方法

`vtkHandleWidget` 继承 `vtkWidget`，内部保存：

```text
Position        控制点位置
Dragging        是否正在拖动
LastX/LastY     上一次鼠标位置
Representation  可选显示表示对象
```

事件流程：

```text
LeftButtonPress   -> 进入 dragging，记录鼠标位置
MouseMove         -> 计算 dx/dy，移动 Position 和 Representation
LeftButtonRelease -> 退出 dragging
```

这里仍然把屏幕 delta 直接映射为 XY 平移，保持教学代码小而直接。

## 这样做的好处

- 把“单个可拖拽控制点”提炼成独立对象。
- 后续 plane widget 可以复用 handle 的交互思想。
- 继续验证 widget 与 representation 分离后的协作方式。
- 不依赖真实渲染，测试能直接验证位置变化。

## 测试覆盖

测试验证：

- handle 默认不处于 dragging。
- `SetPosition()` 能保存三维位置。
- 左键按下后进入 dragging。
- 鼠标移动会改变 handle 位置。
- 鼠标移动会同步移动 representation。
- 左键释放后退出 dragging。

## 和前面阶段的关系

Stage 170：

```text
widget 负责交互
representation 负责显示状态
```

Stage 171：

```text
vtkHandleWidget 负责一个控制点的拖动
```

后续 stage 可以用多个 handle 或一个 plane 参数组合出更复杂的 widget。

## 本阶段边界

本阶段刻意不做：

- 不做命中检测。
- 不绘制 handle。
- 不支持三维世界坐标精确拖动。
- 不支持约束轴或吸附。
- 不管理多个 handle。

这些内容留给后续 stage 扩展。
