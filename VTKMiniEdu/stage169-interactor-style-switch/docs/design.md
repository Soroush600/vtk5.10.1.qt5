# Stage 169 设计说明：Interactor Style Switch

## 目标

Stage 169 加入一个最小的交互风格切换器：

```text
vtkInteractorStyleSwitch
```

它允许运行时在多个 interactor style 之间切换，并把鼠标事件转发给当前 active style。

## 为什么这样设计

前面已经有三类交互风格：

```text
vtkInteractorStyleTrackballCamera   拖动相机
vtkInteractorStyleRubberBandPick    橡皮筋框选
vtkInteractorStyleTrackballActor    拖动 Actor
```

如果窗口层直接持有某一个具体 style，就很难在运行时切换交互模式。Stage 169 用一个很小的切换器把“当前模式”显式表达出来，让上层只面对一个入口。

本阶段没有强行引入共同虚基类，是为了避免为了一个小功能改动三个已存在 style。教学重点放在“事件转发”和“运行时模式切换”本身。

## 新增类

新增：

```text
vtkInteractorStyleSwitch
```

核心接口：

```text
SetTrackballCameraStyle(style)
SetRubberBandPickStyle(style)
SetTrackballActorStyle(style)
SetActiveStyle(styleType)
GetActiveStyle()
OnLeftButtonDown(x, y)
OnMouseMove(x, y)
OnLeftButtonUp(x, y)
OnMouseWheelForward()
OnMouseWheelBackward()
```

`StyleType` 包含：

```text
NoStyle
TrackballCameraStyle
RubberBandPickStyle
TrackballActorStyle
```

## 方法

切换器只保存：

```text
CameraStyle
RubberBandStyle
ActorStyle
ActiveStyle
```

事件到达时按 `ActiveStyle` 判断目标：

```text
active = RubberBandPickStyle  -> 转发给 vtkInteractorStyleRubberBandPick
active = TrackballActorStyle  -> 转发给 vtkInteractorStyleTrackballActor
active = TrackballCameraStyle -> 转发给 vtkInteractorStyleTrackballCamera
```

鼠标滚轮只对相机 style 有意义，因此只在 `TrackballCameraStyle` 激活时转发。

## 这样做的好处

- 把交互模式从窗口层剥离出来。
- 让运行时切换变成一个明确、可测试的对象。
- 不要求已有 style 立即改成继承体系，代码更少。
- 后续可以自然演进到共同基类、命令式快捷键或 toolbar 模式切换。

## 测试覆盖

测试验证：

- switch 默认没有 active style。
- 设置 active style 后能保存当前模式。
- 激活 RubberBandPick 时，鼠标拖拽生成框选区域。
- 激活 RubberBandPick 时，Actor style 不应收到拖动。
- 切换到 TrackballActor 后，鼠标拖拽会平移 Actor。

## 和前面阶段的关系

Stage 167 和 Stage 168 分别说明了两种交互解释方式：

```text
拖拽 -> 框选区域
拖拽 -> Actor 平移
```

Stage 169 说明如何在同一个应用入口中切换这些解释方式：

```text
窗口事件 -> vtkInteractorStyleSwitch -> 当前 active style
```

## 本阶段边界

本阶段刻意不做：

- 不增加键盘快捷键。
- 不接 toolbar 或菜单。
- 不把已有 style 改造成共同虚基类。
- 不处理切换时取消旧 style 的半途拖动状态。
- 不接入真实 Win32 消息循环。

这些内容留给后续 stage 扩展。
