# Stage 152 设计说明：Abort Execute

## 目标

Stage 152 加入最小执行中断机制：

```text
SetAbortExecute(true)
GetAbortExecute()
ClearAbortExecute()
```

并让 `vtkExecutive` 记录最近一次 `REQUEST_DATA` 是否以 abort 状态结束：

```text
GetLastDataRequestAborted()
```

## 为什么这样设计

真实 VTK 中，长时间运行的 reader、filter 或 source 需要允许用户取消执行。例如：

- 文件读取很慢。
- 大数据 filter 正在处理。
- 交互过程中用户改变了参数，旧任务不再需要。

本阶段实现的是协作式中断：

```text
算法在循环中主动检查 abort flag
发现需要中断后自己 return
```

这不是线程强杀，也不是异常跳出。这样更适合教学，因为控制流清楚，状态也容易观察。

## 新增算法状态

`vtkPolyDataAlgorithm` 新增：

```text
AbortExecute
```

以及对应接口：

```text
SetAbortExecute(bool)
GetAbortExecute()
ClearAbortExecute()
```

算法可以在 `RequestData()` 中这样使用：

```text
for each step:
  if GetAbortExecute():
    return
  do work
```

## Executive 记录

`vtkExecutive` 新增：

```text
GetLastDataRequestAborted()
```

当 `REQUEST_DATA` 真正执行后，executive 会读取算法的 abort flag，并记录这次数据请求是否被中断。

如果 cache hit 跳过了 `RequestData()`，则本次 abort 状态为 false。

## 测试策略

测试中新增一个 `vtkAbortProbeAlgorithm`：

- 它在循环中生成点。
- 生成第 3 个点后调用 `SetAbortExecute(true)`。
- 下一轮循环检查到 abort flag 后提前返回。

测试验证：

- 新算法默认没有 abort。
- update 后 abort flag 为 true。
- executive 记录本次 data request 被 abort。
- 循环只执行 3 次。
- 输出只保留 3 个点。
- `ClearAbortExecute()` 可以清除 abort flag。

## 和前面阶段的关系

Stage 145 让 executive 判断是否执行 `RequestData()`。

Stage 152 进一步区分：

```text
RequestData 执行了
但执行过程中可能被算法主动中断
```

这为后续 progress、error 和 pipeline 状态传播打基础。

## 本阶段边界

本阶段刻意不做：

- 不实现线程取消。
- 不抛异常。
- 不自动回滚 partial output。
- 不把 abort 状态沿整条 pipeline 传播。
- 不新增专门的 AbortEvent。

这些内容留给后续事件和错误传播阶段。
