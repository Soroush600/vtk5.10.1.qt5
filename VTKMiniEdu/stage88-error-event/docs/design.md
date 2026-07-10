# Stage 88 设计说明：Error Event

## 目标

Stage 88 加入错误事件，让算法遇到运行时错误时可以通过 observer 传播消息：

```text
vtkPolyDataReader::RequestData()
  -> ReportError("FileName is empty")
    -> InvokeEvent(vtkCommand::ErrorEvent, message)
```

同时算法会保存最近一次错误状态和错误文本。

## 为什么需要这个阶段

前面的 reader 遇到空文件名或打不开文件时只是静默返回。这样调用者很难判断是数据为空，还是读文件失败。

真实 VTK 中，错误、警告、进度都可以通过事件系统传播。这样调用者可以选择：

```text
打印错误日志
弹出错误窗口
停止当前流程
继续但记录诊断信息
```

Stage 88 先实现最小 `ErrorEvent`，并让 `vtkPolyDataReader` 的文件错误走这条路径。

## 主要设计

`vtkCommand` 新增事件 id：

```text
ErrorEvent
WarningEvent
```

`vtkPolyDataAlgorithm` 新增：

```text
ReportError(message)
HasError()
GetLastError()
ClearError()
```

`ReportError()` 做两件事：

```text
保存 LastError
通过 ErrorEvent 把 message 作为 callData 发给观察者
```

`vtkPolyDataReader` 在以下情况报告错误：

```text
FileName 为空
文件无法打开
```

## 这样设计的好处

- 复用已有 observer 机制，不引入新的回调系统。
- 错误消息通过 `callData` 传递，观察者可以立即读取。
- 算法自身保存最近错误，调用者也可以在 Update 后主动查询。
- reader 不再静默失败，调试管线更直接。
- 为后续 pipeline debug trace 和应用层错误展示打基础。

## 做了哪些简化

Stage 88 暂时不实现：

```text
错误码
错误对象
异常机制
多条错误历史
warning 的具体触发场景
全局输出窗口
```

当前只实现：

```text
ErrorEvent
WarningEvent 常量
LastError
HasError / ClearError
vtkPolyDataReader 文件错误报告
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage88.cpp
```

再看源码：

```text
MiniVTK/vtkCommand.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyDataReader.h
```

这一阶段的重点是理解：错误也是 pipeline 执行过程的一部分。用事件传播错误，可以让算法和 UI / 日志系统解耦。
