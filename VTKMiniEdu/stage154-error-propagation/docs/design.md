# Stage 154 设计说明：Error Propagation

## 目标

Stage 154 加入错误转发机制：

```text
vtkErrorForwarder
```

它监听子算法的 `ErrorEvent`，并把错误同步到父算法：

```text
parent.ReportError(message)
```

这样父算法会同时得到：

```text
HasError() == true
GetLastError() == 子算法错误消息
父算法自己的 ErrorEvent
```

## 为什么这样设计

真实 VTK pipeline 中，错误可能发生在 reader、filter 或内部子算法中。应用层通常监听的是外层对象，如果错误只停留在子算法内部，外层 workflow 就很难统一处理。

本阶段用最小机制表达：

```text
子算法错误 -> observer command -> 父算法错误状态 -> 应用层 observer
```

这和上一阶段的 progress chain 是同一类模式。

## 新增类

新增：

```text
vtkErrorForwarder
```

它继承自：

```text
vtkCommand
```

核心接口：

```text
SetTarget(vtkPolyDataAlgorithm*)
Execute(caller, eventId, callData)
```

当收到 `vtkCommand::ErrorEvent` 时，它从 `callData` 读取错误字符串，并调用目标算法：

```text
Target->ReportError(message)
```

## 错误传播链

本阶段形成这样的事件链：

```text
child.ReportError("child reader failed")
  -> child HasError = true
  -> child InvokeEvent(ErrorEvent, message)
  -> vtkErrorForwarder::Execute(...)
  -> parent.ReportError(message)
  -> parent HasError = true
  -> parent InvokeEvent(ErrorEvent, message)
  -> application observer
```

这说明错误不仅能被记录，也能通过 observer 继续向外传递。

## 测试覆盖

测试验证：

- 子算法 `ReportError()` 后，父算法 `HasError()` 为 true。
- 父算法 `GetLastError()` 等于子算法错误消息。
- 父算法会发出一次 ErrorEvent。
- 应用层 observer 能收到同一条错误消息。

## 和前面阶段的关系

Stage 153 处理 progress：

```text
子算法 ProgressEvent -> 父算法 ProgressEvent
```

Stage 154 处理 error：

```text
子算法 ErrorEvent -> 父算法 ErrorEvent
```

两者共同说明 VTK observer 机制不仅能通知 UI，也能在对象层之间建立状态传播链。

## 本阶段边界

本阶段刻意不做：

- 不区分 warning、error、fatal error。
- 不加入错误码。
- 不聚合多条错误历史。
- 不自动 abort 父算法。
- 不递归遍历整条 pipeline。

这些内容留给后续错误处理和调试工具阶段。
