# Stage 168 设计说明：Trackball Actor Style

## 目标

Stage 168 加入一个最小的 Actor 拖动交互风格：

```text
vtkInteractorStyleTrackballActor
```

它把鼠标左键拖动转换为目标 `vtkActor` 的模型变换平移。

## 为什么这样设计

前面阶段已经有：

```text
vtkActor::GetTransform()
vtkTransform::Translate()
vtkActor::GetDragable()
```

也已经有橡皮筋框选风格：

```text
vtkInteractorStyleRubberBandPick
```

Stage 168 继续沿着 interactor style 的方向，把“鼠标事件解释为场景对象操作”这一层单独提炼出来。它不直接处理 Win32 消息，也不依赖真实 OpenGL 窗口，测试可以直接调用事件方法观察 Actor 的 transform 是否变化。

## 新增类

新增：

```text
vtkInteractorStyleTrackballActor
```

核心接口：

```text
SetActor(actor)
GetActor()
OnLeftButtonDown(x, y)
OnMouseMove(x, y)
OnLeftButtonUp(x, y)
GetIsDragging()
GetLastX()
GetLastY()
```

## 方法

内部状态非常少：

```text
Actor       当前被拖动的 actor
Dragging    是否正在拖动
LastX/Y     上一次鼠标位置
```

事件流程：

```text
LeftButtonDown  -> 如果 Actor 存在且 Dragable，进入 dragging
MouseMove       -> 计算 dx/dy，把 Actor 沿 XY 平移
LeftButtonUp    -> 应用最后一次移动，退出 dragging
```

这里把屏幕像素 delta 直接映射为模型空间 XY 平移，是为了让学习重点集中在交互状态机和 transform 调用链上。

## 这样做的好处

- 展示 interactor style 如何把输入事件转换为对象变换。
- 复用已有 `vtkActor`、`vtkProp3D`、`vtkTransform`，不引入额外系统。
- 类本身很小，适合直接阅读源码理解职责边界。
- 为后续运行时切换交互风格、widget 表示层和更真实的拾取拖动打基础。

## 测试覆盖

测试验证：

- 默认不处于 dragging。
- 没有 Actor 时左键按下不会进入拖动。
- 设置 Actor 后左键按下会进入拖动。
- 鼠标移动会按 dx/dy 平移 Actor。
- 鼠标移动后会更新最后鼠标位置。
- 左键释放会退出 dragging。

## 和前面阶段的关系

Stage 167 关注框选：

```text
鼠标拖拽 -> vtkAreaPicker
```

Stage 168 关注对象拖动：

```text
鼠标拖拽 -> vtkActor::GetTransform()->Translate()
```

二者共同说明 VTK 交互层的一个基本思路：底层窗口系统只提供输入事件，具体解释由不同 interactor style 完成。

## 本阶段边界

本阶段刻意不做：

- 不自动拾取鼠标下的 Actor。
- 不把 display 坐标转换为严格的 world 坐标。
- 不处理旋转、缩放或约束轴。
- 不接入真实 `vtkRenderWindowInteractor` style 切换。
- 不触发窗口重绘。

这些内容留给后续 stage 扩展。
