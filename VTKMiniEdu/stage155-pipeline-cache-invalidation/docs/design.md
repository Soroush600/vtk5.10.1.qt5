# Stage 155 设计说明：Pipeline Cache Invalidation

## 目标

Stage 155 加入一个教学用缓存检查器：

```text
vtkPipelineCacheInspector
```

它读取算法的关键时间戳，并给出当前 pipeline 是否需要重新执行的判断结果。

## 为什么这样设计

前面阶段已经逐步加入：

```text
BuildTime / ExecuteTime
Algorithm MTime
Input MTime
demand-driven update
cache hit
```

但这些规则分散在 `vtkPolyDataAlgorithm` 和 `vtkExecutive` 中。Stage 155 用一个独立 inspector 把规则显式展示出来，方便学习者理解缓存为什么有效或失效。

## 新增类

新增：

```text
vtkPipelineCacheInspector
```

核心接口：

```text
Inspect(vtkPolyDataAlgorithm*)
GetBuildTime()
GetAlgorithmMTime()
GetNeedsExecute()
GetReason()
```

它不是 pipeline 的执行者，只是观察者。

## 缓存判断规则

当前 MiniVTK 的核心规则是：

```text
BuildTime < AlgorithmMTime  => 算法参数或对象状态修改，需要执行
BuildTime < InputMTime      => 输入数据更新，需要执行
否则                        => cache valid，可以跳过 RequestData
```

`vtkPipelineCacheInspector` 复用算法已有的：

```text
IsPipelineOutOfDate()
```

并给出简化原因：

```text
algorithm modified
input modified
cache valid
```

## 测试覆盖

测试验证：

- 新算法 `BuildTime` 为 0，因此需要执行。
- 新算法的失效原因是 `algorithm modified`。
- update 后 cache 变为有效。
- inspector 暴露的 build time 与算法一致。
- 算法 `Modified()` 后 cache 再次失效。
- inspector 暴露的 algorithm mtime 与算法一致。

## 和前面阶段的关系

Stage 144 引入时间戳视角。

Stage 145 把时间戳用于 demand-driven 执行判断。

Stage 155 把这些规则整理成一个可观察对象。

学习路径是：

```text
先知道有哪些时间戳
再知道执行时如何判断
最后能解释为什么 cache hit 或 cache miss
```

## 本阶段边界

本阶段刻意不做：

- 不改变 executive 的执行逻辑。
- 不实现完整输入图递归分析。
- 不输出多输入的详细原因列表。
- 不处理 information key 对 cache 的影响。
- 不保存历史诊断记录。

这些内容留给后续 executive debug graph 和 profiler 阶段。
