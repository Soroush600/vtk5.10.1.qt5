# Stage 191 设计说明：Scripted Scene File

## 目标

Stage 191 加入一个最小脚本场景文件加载器：

```text
vtkScriptedSceneFile
```

它读取文本文件中的多行命令，并逐行应用到 `vtkMiniViewer`。

## 为什么这样设计

Stage 190 已经能执行单行文本命令，但真实应用里常见的需求是把一组 viewer 设置保存成文件，再一次性恢复。

本阶段只保留最核心的数据流：

```text
脚本文本文件 -> 逐行读取 -> vtkMiniConsoleCommands -> vtkMiniViewer
```

这样能看清楚“脚本层”和“命令层”的分工：脚本文件只负责组织多行命令，具体命令含义仍由 console command 解释。

## 新增类

新增：

```text
vtkScriptedSceneFile
```

核心接口：

```text
Load(viewer, fileName)
GetExecutedCommandCount()
GetFailedCommandCount()
```

## 脚本格式

脚本文件是一行一个命令：

```text
# simple scripted scene

color 0.4 0.5 0.6
line_width 6
representation points
camera_position 2 3 4
camera_parallel off
```

规则：

- 空行会被忽略。
- 以 `#` 开头的行会被当作注释。
- 其他行交给 `vtkMiniConsoleCommands` 执行。

## 方法

`Load()` 会先清空统计值，然后打开文件并逐行处理：

```text
Trim(line)
跳过空行和注释
console.Execute(viewer, line)
统计成功和失败数量
```

如果文件不存在、viewer 为空，或者有命令执行失败，则返回 `false`。

## 这样做的好处

- 脚本文件格式足够小，便于阅读和手写。
- 复用 stage190 的命令解释器，不重复实现命令语义。
- 把“文件读取”和“命令执行”分开，边界清楚。
- 为后续回归测试、批处理 viewer 设置和源码阅读示例做准备。
- 统计成功/失败命令数量，便于测试和调试。

## 测试覆盖

测试验证：

- 缺失文件会加载失败。
- 能读取脚本文件。
- 能跳过注释和空行。
- 能统计成功命令数量。
- 能统计失败命令数量。
- 能通过脚本修改 actor 颜色、线宽和显示模式。
- 能通过脚本修改 active camera 的位置和投影模式。

## 和前面阶段的关系

Stage 190：

```text
vtkMiniConsoleCommands -> 执行单行命令
```

Stage 191：

```text
vtkScriptedSceneFile -> 从文件读取多行命令
```

两者组合后，MiniVTK 已经具备了一个很小的“脚本驱动 viewer”模型。

## 本阶段边界

本阶段刻意不做：

- 不做变量。
- 不做 include。
- 不做条件语句。
- 不做循环。
- 不做复杂错误对象。
- 不自动触发 `Render()`。
- 不解析几何数据文件。

这些内容如果继续扩展，应当独立成新的 stage，而不是塞进当前脚本加载器。
