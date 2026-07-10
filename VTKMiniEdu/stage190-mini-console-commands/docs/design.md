# Stage 190 设计说明：Mini Console Commands

## 目标

Stage 190 加入一个最小文本命令解释器：

```text
vtkMiniConsoleCommands
```

它接收一行文本命令，并修改 `vtkMiniViewer` 中的 actor 属性或 active camera。

## 为什么这样设计

真实 VTK 工具经常会有脚本、命令行、调试控制台或 UI 面板。它们看起来不同，但底层都在做一件事：

```text
外部输入 -> 解析命令 -> 修改 viewer 对象图 -> 触发后续渲染
```

本阶段只保留中间最关键的一段，不做完整交互控制台，也不做窗口输入事件。这样能先看清楚“应用层命令如何驱动 VTK 对象”。

## 新增类

新增：

```text
vtkMiniConsoleCommands
```

核心接口：

```text
Execute(viewer, line)
GetLastCommand()
```

## 支持的命令

当前支持：

```text
color r g b
line_width value
point_size value
representation surface|wireframe|points
camera_position x y z
camera_parallel on|off
```

这些命令覆盖两类最常见的运行时控制：

```text
actor property 控制
camera 控制
```

## 方法

`Execute()` 使用 `std::istringstream` 做简单拆词：

```text
命令名 参数1 参数2 ...
```

解析成功后直接访问 `vtkMiniViewer` 暴露的对象：

```text
viewer->GetActor()->GetProperty()
viewer->GetRenderer()->GetActiveCamera()
```

未知命令、参数不足或 viewer 为空时返回 `false`。

## 这样做的好处

- 不引入 GUI、终端循环或复杂脚本语言。
- 让应用层命令和 VTK 对象图之间的关系非常直接。
- 复用前面已经存在的 `vtkProperty`、`vtkCamera` 和 `vtkMiniViewer`。
- 为后续脚本场景文件、回归测试命令和 viewer 调试工具做准备。
- 测试可以直接验证命令执行后的对象状态。

## 测试覆盖

测试验证：

- viewer 为空时命令失败。
- `color` 能修改 actor 颜色。
- `line_width` 能修改线宽。
- `representation wireframe` 能修改显示模式。
- `camera_position` 能修改 active camera 位置。
- `camera_parallel on` 能切换平行投影。
- 未知命令失败，并记录最后命令名。

## 和前面阶段的关系

Stage 188：

```text
vtkPropertyEditorLite -> 属性编辑对象
```

Stage 189：

```text
vtkCameraControlPanelLite -> 相机编辑对象
```

Stage 190：

```text
vtkMiniConsoleCommands -> 文本命令驱动 viewer 对象图
```

它把运行时控制从“对象 API 调用”提升到“文本命令调用”，但仍然保持足够小，便于阅读。

## 本阶段边界

本阶段刻意不做：

- 不做交互式 REPL。
- 不处理命令历史。
- 不做复杂语法、变量或表达式。
- 不自动调用 `Render()`。
- 不做错误消息对象。
- 不做脚本文件读取。

脚本文件会放到后续 stage 中独立实现。
