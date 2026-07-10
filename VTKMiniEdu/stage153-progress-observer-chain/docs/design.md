# Stage 153 设计说明：Progress Observer Chain

## 目标

Stage 153 加入进度转发机制：

```text
vtkProgressForwarder
```

它监听子算法的 `ProgressEvent`，把子算法进度映射到父算法的一段进度区间，然后调用父算法的：

```text
UpdateProgress(mappedProgress)
```

## 为什么这样设计

真实 VTK 中，一个复杂算法内部可能调用多个子算法。应用层通常只关心最外层算法的总进度，而不是每个子算法自己的局部进度。

例如：

```text
父算法总进度 0.0 -> 1.0
子算法 A 占 0.0 -> 0.3
子算法 B 占 0.3 -> 0.8
子算法 C 占 0.8 -> 1.0
```

当子算法 B 报告 50% 时，父算法应该报告：

```text
0.3 + (0.8 - 0.3) * 0.5 = 0.55
```

本阶段实现这个映射的最小机制。

## 新增类

新增：

```text
vtkProgressForwarder
```

它继承自：

```text
vtkCommand
```

核心接口：

```text
SetTarget(vtkPolyDataAlgorithm*)
SetRange(start, end)
Execute(caller, eventId, callData)
```

其中 `callData` 是 `vtkPolyDataAlgorithm::UpdateProgress()` 传出的 `double*`。

## Observer Chain

本阶段形成这样的事件链：

```text
child.UpdateProgress(x)
  -> child InvokeEvent(ProgressEvent, &x)
  -> vtkProgressForwarder::Execute(...)
  -> parent.UpdateProgress(mappedX)
  -> parent InvokeEvent(ProgressEvent, &mappedX)
  -> application observer
```

这说明 progress 可以通过 observer 从子算法传播到父算法，再传播给应用层。

## 测试覆盖

测试中：

```text
child progress: 0.0, 0.5, 1.0
range: 0.25 -> 0.75
```

应映射为：

```text
0.25, 0.50, 0.75
```

测试验证：

- 子算法每发一次进度，父算法 observer 都能收到一次。
- 子算法完成时，父算法 progress 等于 range 终点。
- 应用层 observer 收到的最后进度值也是 range 终点。

## 和前面阶段的关系

Stage 152 加入 abort flag，说明长流程可以中断。

Stage 153 加入 progress chain，说明长流程还应该能报告执行进度。

这两个阶段共同补齐长时间 pipeline 操作的两个基本控制面：

```text
取消
进度
```

## 本阶段边界

本阶段刻意不做：

- 不实现多子算法自动加权。
- 不保存 progress message 文本。
- 不处理 progress 反向传播。
- 不自动 clamp 超出 0..1 的 progress。
- 不新增专门的父算法类。

这些内容留给后续应用框架和调试工具阶段。
