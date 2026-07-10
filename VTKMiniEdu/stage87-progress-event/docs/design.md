# Stage 87 设计说明：Progress Event

## 目标

Stage 87 让算法在真正执行数据生成时发出进度事件：

```text
UpdateInternal()
  -> UpdateProgress(0.0)
  -> RequestData()
  -> UpdateProgress(1.0)
```

事件通过现有 observer 机制发送，事件 id 为 `vtkCommand::ProgressEvent`。

## 为什么需要这个阶段

前面的 pipeline 已经有 request、information、update extent，但外部还不能观察算法执行过程。真实 VTK 中，长时间运行的 reader/filter 通常会报告进度，用于：

```text
进度条
取消任务
调试算法执行顺序
记录 pipeline 状态
```

Stage 87 先实现最小进度事件：开始为 0.0，结束为 1.0。

## 主要设计

`vtkCommand` 新增事件 id：

```text
ProgressEvent
```

`vtkCallbackCommand` 的 callback 签名扩展为：

```text
caller
eventId
clientData
callData
```

这样 progress 值可以通过 `callData` 传给观察者。

`vtkPolyDataAlgorithm` 新增：

```text
Progress
GetProgress()
UpdateProgress(double)
```

只有当缓存判断决定需要重新执行 `RequestData()` 时，才发送 progress 事件。

## 这样设计的好处

- 复用已有 observer 机制，不引入新的回调系统。
- progress 值通过 `callData` 传递，和 VTK 常见事件风格一致。
- 缓存命中不发送进度，避免误导调用者以为算法重新执行。
- 为后续 error/warning event 和 pipeline debug trace 打基础。

## 做了哪些简化

Stage 87 暂时不实现：

```text
中间进度值
取消执行
多线程进度
reader/filter 内部细粒度进度
progress 文本消息
```

当前只实现：

```text
ProgressEvent
UpdateProgress(0.0)
UpdateProgress(1.0)
GetProgress()
callback 转发 callData
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage87.cpp
```

再看源码：

```text
MiniVTK/vtkCommand.h
MiniVTK/vtkCallbackCommand.h
MiniVTK/vtkPolyDataAlgorithm.h
```

这一阶段的重点是理解：progress 是算法执行过程中的事件，不是算法输出数据。它适合通过 observer 机制观察，而不是通过数据对象保存。
