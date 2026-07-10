# Stage 89 设计说明：Pipeline Debug Trace

## 目标

Stage 89 给 pipeline 加入调试 trace，让一次 `Update()` 的调度路径可以被记录下来：

```text
REQUEST_DATA update
execute RequestData
REQUEST_DATA update
cache hit
```

trace 使用已有的 `vtkDebugLogger`，不引入新的日志系统。

## 为什么需要这个阶段

前面的阶段已经有 executive、request、information、progress、error，但调试时仍然需要直接观察：

```text
Update 是否进入 executive
RequestData 是否真的执行
缓存是否命中
request 类型是什么
```

Stage 89 先记录最核心的管线轨迹，帮助学习者理解一次 `Update()` 背后的控制流。

## 主要设计

`vtkExecutive` 新增：

```text
SetDebugLogger()
GetDebugLogger()
```

当 `vtkExecutive::Update()` 收到一次更新调用时，记录：

```text
category = pipeline
message = REQUEST_DATA update
```

当 `vtkPolyDataAlgorithm::UpdateInternal()` 判断需要执行时，记录：

```text
execute RequestData
```

当缓存命中时，记录：

```text
cache hit
```

## 这样设计的好处

- 复用 Stage 59 的 `vtkDebugLogger`，保持日志结构简单。
- trace 挂在 executive 上，调用者可以按需开启或关闭。
- request trace 和执行 trace 分开，能看出“进入调度”和“真正执行”的区别。
- 缓存命中也有记录，便于理解 ModifiedTime 和 BuildTime。

## 做了哪些简化

Stage 89 暂时不实现：

```text
缩进式调用栈
算法类名自动打印
输入端口遍历 trace
输出端口 trace
日志级别
全局 logger
```

当前只实现：

```text
executive 持有可选 vtkDebugLogger
REQUEST_DATA update trace
execute RequestData trace
cache hit trace
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage89.cpp
```

再看源码：

```text
MiniVTK/vtkExecutive.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkDebugLogger.h
```

这一阶段的重点是理解：一次 `Update()` 不等于一次 `RequestData()`。debug trace 可以把调度、执行和缓存命中区分开。
