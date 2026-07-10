# Stage 149 设计说明：Pass Through Filter

## 目标

Stage 149 加入：

```text
vtkPassThroughFilter
```

它读取一个输入 `vtkPolyData`，并把输入结构直接传到输出。

这个 filter 的重点不是改变数据，而是帮助观察 pipeline 调度。

## 为什么这样设计

学习 VTK pipeline 时，不是所有 filter 都必须改变几何。有些 filter 的价值在于：

- 作为 pipeline 中间节点。
- 观察 update 是否触发。
- 观察 cache hit 是否跳过执行。
- 观察输入 MTime 如何影响下游。

`vtkPassThroughFilter` 正好适合做这种教学探针。

## 数据传递方式

本阶段使用：

```text
vtkPolyData::ShallowCopy(input)
```

这样输出会获得输入的点、cell 和属性引用语义，符合“轻量传递”的教学目标。

如果输入为空，`ShallowCopy(0)` 会得到空输出。

## 调度观察

`vtkPassThroughFilter` 新增：

```text
GetPassCount()
```

它记录 `RequestData()` 真正执行的次数。

配合 stage145 的 demand-driven 规则，可以观察到：

```text
第一次 Update() -> 执行
第二次 Update() -> cache hit，跳过
输入数据 Modified() -> 再次执行
```

这比只看输出数据更清楚，因为 pass-through 本身不改变几何，执行次数能直接显示 pipeline 是否真的跑了。

## 输入时间戳

`vtkPassThroughFilter` 覆盖：

```text
GetInputMTime()
```

它返回输入数据的 MTime。只要输入数据更新，filter 的 `IsPipelineOutOfDate()` 就会返回 true，下一次 update 会执行 `RequestData()`。

## 和前面阶段的关系

Stage 147 说明多输入读取。

Stage 148 说明 append 时必须处理 point id 偏移。

Stage 149 则回到最小 filter：

```text
输入是什么，输出就是什么
```

这样可以单独观察 pipeline 调度，而不被几何处理细节干扰。

## 测试覆盖

本阶段测试验证：

- pass-through 会复制输入点。
- pass-through 会复制输入三角形。
- 第一次 update 会增加 pass count。
- cache hit 不会再次增加 pass count。
- 输入数据修改后，再次 update 会重新执行。

## 本阶段边界

本阶段刻意不做：

- 不深拷贝数据。
- 不改变点、cell 或属性数组。
- 不实现多输入 pass-through。
- 不作为 mapper 或 writer 的终端 sink。

这些内容留给后续 pipeline 和数据复制语义阶段。
