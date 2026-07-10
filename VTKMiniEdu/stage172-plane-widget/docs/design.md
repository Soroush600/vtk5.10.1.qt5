# Stage 172 设计说明：Plane Widget

## 目标

Stage 172 加入一个最小交互式平面 widget：

```text
vtkPlaneWidget
```

它保存平面的 origin 和 normal，并把鼠标拖动转换为平面 origin 的 XY 平移。

## 为什么这样设计

前面已经有：

```text
vtkWidget
vtkWidgetRepresentation
vtkHandleWidget
vtkPlane
```

真实 VTK 中的 plane widget 通常用于交互式裁剪、切片、测量和探查。完整实现会包含多个 handle、平面轮廓、法向箭头和拾取逻辑。Stage 172 只保留最核心的教学结构：一个 widget 保存平面参数，并响应拖动改变平面位置。

## 新增类

新增：

```text
vtkPlaneWidget
```

核心接口：

```text
SetOrigin(x, y, z)
GetOrigin()
SetNormal(x, y, z)
GetNormal()
GetDragging()
SetRepresentation(representation)
GetRepresentation()
HandleEvent(eventType, x, y)
```

## 方法

`vtkPlaneWidget` 继承 `vtkWidget`，内部保存：

```text
Origin          平面上一点
Normal          平面法向
Dragging        是否正在拖动
LastX/LastY     上一次鼠标位置
Representation  可选显示表示对象
```

事件流程：

```text
LeftButtonPress   -> 进入 dragging
MouseMove         -> 用 dx/dy 平移 Origin 和 Representation
LeftButtonRelease -> 退出 dragging
```

本阶段仍然把屏幕 delta 直接映射到 XY 平移，目的是保持源码足够少，先看清 widget 对平面参数的持有和修改关系。

## 这样做的好处

- 把“可交互平面”提炼为独立对象。
- 为下一阶段用 plane widget 驱动 clip filter 做准备。
- 继续沿用 widget/representation 分离结构。
- 测试可以直接验证平面参数变化，不需要真实渲染。

## 测试覆盖

测试验证：

- plane widget 默认不处于 dragging。
- 能保存 origin。
- 能保存 normal。
- 左键按下后进入 dragging。
- 鼠标移动会平移 origin。
- 鼠标移动会同步移动 representation。
- 左键释放后退出 dragging。

## 和前面阶段的关系

Stage 171 加入单个控制点：

```text
vtkHandleWidget -> 一个可拖拽点
```

Stage 172 扩展到平面参数：

```text
vtkPlaneWidget -> origin + normal + 拖动平移
```

后续 stage 可以把这个 widget 的 origin/normal 转换为 `vtkPlane`，再传给 `vtkClipPolyData`。

## 本阶段边界

本阶段刻意不做：

- 不做平面四角 handle。
- 不做法向旋转。
- 不做鼠标命中检测。
- 不渲染平面轮廓或法向箭头。
- 不直接驱动 clip filter。

这些内容留给后续 stage 扩展。
