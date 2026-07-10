# Stage 145 设计说明：Demand Driven Pipeline

## 目标

Stage 145 把“是否真的执行 `RequestData()`”这个决定放到 `vtkExecutive` 的 `REQUEST_DATA` 阶段。

前面阶段虽然已经有缓存判断，但判断逻辑主要藏在：

```text
vtkPolyDataAlgorithm::UpdateInternal()
```

本阶段改成更接近 VTK pipeline 的表达：

```text
Executive 发起 REQUEST_DATA
Executive 比较时间戳
Executive 决定执行或跳过 RequestData
```

## 为什么这样设计

VTK 的 pipeline 不是每次 `Update()` 都重新生成数据。它会根据对象修改时间和执行时间判断输出是否过期。

教学版保留一个很小的规则：

```text
如果算法 MTime 晚于执行时间，需要执行。
如果输入 MTime 晚于执行时间，需要执行。
否则跳过 RequestData，复用已有输出。
```

这就是 demand-driven pipeline 的最小核心：下游请求更新，但上游只有在必要时才真正产出数据。

## 新增接口

`vtkExecutive` 新增两个观察接口：

```text
GetLastDataRequestExecuted()
GetSkippedDataRequestCount()
```

它们不是完整 VTK API，而是教学用的探针：

- `GetLastDataRequestExecuted()`：观察最近一次 `REQUEST_DATA` 是否真的执行了 `RequestData()`。
- `GetSkippedDataRequestCount()`：观察 executive 因 cache hit 跳过数据执行的次数。

这些接口能直接说明：request 被记录，不等于数据阶段一定会执行。

## 算法过期判断

`vtkPolyDataAlgorithm` 新增：

```text
IsPipelineOutOfDate()
```

当前规则只比较：

```text
BuildTime
Algorithm MTime
Input MTime
```

也就是说：

- 第一次 update：`BuildTime` 为 0，必须执行。
- 第二次 update：算法和输入都没变，可以跳过。
- 算法参数改变：算法 MTime 前进，需要执行。
- 上游输入改变：输入 MTime 前进，需要执行。

## 和 Stage 144 的关系

Stage 144 先把时间戳拆开：

```text
算法 MTime
输出数据 MTime
执行时间
```

Stage 145 才使用这些时间戳做执行决策。

这样设计的好处是学习路径清楚：

```text
先看见时间戳是什么
再理解时间戳如何驱动 pipeline
```

## 测试覆盖

本阶段测试验证：

- 新 executive 默认没有执行过数据请求。
- 第一次 `Update()` 会执行 `RequestData()`。
- 第二次 `Update()` 在 cache hit 时跳过 `RequestData()`。
- 跳过次数会被 executive 记录。
- 算法 `Modified()` 后再次 `Update()` 会重新执行 `RequestData()`。
- 原有三段 request history 仍然保留。

## 本阶段边界

本阶段刻意不做：

- 不实现完整 `vtkStreamingDemandDrivenPipeline`。
- 不做多输入、多输出的复杂时间合并。
- 不把 `REQUEST_INFORMATION` 和 `REQUEST_UPDATE_EXTENT` 也做缓存跳过。
- 不实现真实 VTK 的 update extent 传播规则。

这些内容留给后续 pipeline 深化阶段。
