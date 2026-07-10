# Stage 194 设计说明：Performance Counter

## 目标

Stage 194 加入一个最小性能计数器：

```text
vtkPerformanceCounter
```

它统计渲染和管线中的关键事件数量，包括帧数、draw call、buffer upload、上传字节数和 pipeline update。

## 为什么这样设计

前面已经有 `vtkRenderTimer` 和 `vtkPipelineProfiler`，它们更偏向时间测量。本阶段补充的是另一类常见性能信息：

```text
发生了多少次
平均每帧发生多少次
```

真实 VTK/OpenGL 调试时，性能问题不只来自“某一步耗时长”，也可能来自 draw call 过多、buffer 反复上传、pipeline update 过频繁。

## 新增类

新增：

```text
vtkPerformanceCounter
```

核心接口：

```text
BeginFrame()
EndFrame()
RecordDrawCall()
RecordBufferUpload(numberOfBytes)
RecordPipelineUpdate()
GetFrameCount()
GetDrawCallCount()
GetBufferUploadCount()
GetUploadedByteCount()
GetPipelineUpdateCount()
GetAverageDrawCallsPerFrame()
BuildSummary()
Reset()
```

## 方法

本类只保存累计计数：

```text
FrameCount
DrawCallCount
BufferUploadCount
UploadedByteCount
PipelineUpdateCount
```

`BeginFrame()` 标记当前进入一帧，`EndFrame()` 在这一帧打开时增加帧计数。

`BuildSummary()` 输出一行便于调试的文本：

```text
frames=2 drawCalls=3 uploads=2 uploadedBytes=192 pipelineUpdates=1
```

## 这样做的好处

- 和计时类分开，职责清楚。
- 能表达 OpenGL 渲染性能中常见的事件数量问题。
- 不依赖真实窗口或 GPU，测试稳定。
- 可以后续接入 mapper、render pass 或 render window。
- 代码很小，便于学习“性能观测对象”的基本形状。

## 测试覆盖

测试验证：

- 初始帧数为 0。
- 能统计帧数。
- 能统计 draw call。
- 能统计 buffer upload 次数。
- 能累计上传字节数。
- 能统计 pipeline update。
- 能计算平均每帧 draw call。
- summary 中包含关键计数字段。
- `Reset()` 能清空计数。

## 和前面阶段的关系

Stage 94：

```text
vtkRenderTimer -> 记录帧和管线阶段耗时
```

Stage 175：

```text
vtkPipelineProfiler -> 记录 algorithm update 耗时
```

Stage 194：

```text
vtkPerformanceCounter -> 记录渲染和管线事件数量
```

三者合起来构成一个最小性能观察工具集。

## 本阶段边界

本阶段刻意不做：

- 不接入真实 OpenGL draw call。
- 不自动测量时间。
- 不做滑动窗口统计。
- 不做 FPS 曲线。
- 不输出 JSON。
- 不做 UI 面板。

这些可以在后续调试工具或 viewer overlay 阶段继续扩展。
