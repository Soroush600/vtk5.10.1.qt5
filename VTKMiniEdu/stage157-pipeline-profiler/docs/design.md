# Stage 157 设计说明：Pipeline Profiler

## 目标

Stage 157 加入一个教学用 pipeline profiler：

```text
vtkPipelineProfiler
```

它包装一次算法 `Update()`，记录执行次数、最近一次耗时和累计耗时。

## 为什么这样设计

前面阶段已经能看到 pipeline 为什么执行、为什么 cache hit，以及 executive 经历了哪些 request。Stage 157 继续补上另一个调试视角：

```text
这次 Update 花了多久
这个算法被 profile 了几次
累计观察到多少耗时
```

它不是完整性能分析器，而是一个教学入口：先理解 profiler 应该放在 pipeline 外侧观察执行，再考虑后续怎样把信息接入 executive、request 或多算法图。

## 新增类

新增：

```text
vtkPipelineProfiler
```

核心接口：

```text
ProfileUpdate(vtkPolyDataAlgorithm*)
GetProfiledAlgorithm()
GetExecutionCount()
GetLastElapsedSeconds()
GetTotalElapsedSeconds()
Reset()
```

`ProfileUpdate()` 调用目标算法的 `Update()`，并用 `std::chrono::steady_clock` 记录这次调用的墙钟耗时。

## 这样做的好处

- profiler 和算法实现解耦，不需要把计时代码塞进每个 filter。
- 计时逻辑非常小，便于对照理解真实 VTK 中更复杂的计时、observer 和 debug 工具。
- 保留 cache hit 的真实行为：第二次 `Update()` 仍然会被 profile，但算法内部是否跳过 `RequestData()` 由 executive 决定。
- 后续可以自然扩展到每个 request 分段计时、多算法统计和 profile report。

## 方法

本阶段使用的核心方法是外部包裹：

```text
begin = now()
algorithm->Update()
end = now()
elapsed = end - begin
```

然后把结果累计到 profiler 自己的成员变量中。这样可以保持算法、executive 和 profiler 的职责边界清楚。

## 测试覆盖

测试验证：

- 第一次 `ProfileUpdate()` 后执行次数为 1。
- profiler 暴露累计耗时。
- profiler 暴露最近一次耗时。
- 第二次 `ProfileUpdate()` 后执行次数累计为 2。
- profiler 记住最近被观察的算法指针。

## 和前面阶段的关系

Stage 155 解释 cache invalidation。

Stage 156 输出 executive request 调度图。

Stage 157 记录一次 `Update()` 的外部耗时。

学习路径是：

```text
先知道为什么执行
再知道执行经过哪些阶段
最后知道这次执行花了多久
```

## 本阶段边界

本阶段刻意不做：

- 不修改 executive 内部流程。
- 不区分 `REQUEST_INFORMATION`、`REQUEST_UPDATE_EXTENT` 和 `REQUEST_DATA` 的分段耗时。
- 不递归统计上游 pipeline。
- 不做平均值、最大值、最小值等统计。
- 不输出 profile report 文本。

这些内容留给后续 stage 扩展。
