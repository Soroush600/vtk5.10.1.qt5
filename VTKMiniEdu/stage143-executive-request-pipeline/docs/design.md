# Stage 143 设计说明：Executive Request Pipeline

## 目标

Stage 143 把 executive 的一次 update 拆成三段 request：

```text
REQUEST_INFORMATION
REQUEST_UPDATE_EXTENT
REQUEST_DATA
```

前面阶段只有 `REQUEST_DATA`。这可以表达更接近 VTK 的 demand-driven pipeline 执行顺序。

## 三段 request 的意义

### REQUEST_INFORMATION

用于传播数据描述信息。

例如真实 VTK 中常见的信息包括：

```text
WHOLE_EXTENT
SPACING
ORIGIN
TIME_STEPS
```

当前 MiniVTK 只提供 hook：

```text
vtkPolyDataAlgorithm::RequestInformation()
```

默认什么都不做，派生类可以覆盖。

### REQUEST_UPDATE_EXTENT

用于协商本次需要更新的数据范围。

例如上游数据可能很大，下游只请求其中一块：

```text
UPDATE_EXTENT
UPDATE_PIECE_NUMBER
UPDATE_NUMBER_OF_PIECES
```

当前 MiniVTK 会把算法上设置的 update extent 放入 request information：

```text
request.GetInformation()->SetExtent("update-extent", extent)
```

并调用：

```text
vtkPolyDataAlgorithm::RequestUpdateExtent()
```

### REQUEST_DATA

用于真正生成输出数据。

本阶段保留已有的：

```text
vtkPolyDataAlgorithm::UpdateInternal()
```

因此旧的缓存判断仍然存在。executive 只是先记录 `REQUEST_DATA` request，再让算法决定是否真的执行 `RequestData()`。

## Request History

`vtkExecutive` 新增 request 历史：

```text
GetNumberOfRequests()
GetRequest(index)
GetRequestType(index)
GetRequestName(index)
```

一次 update 后，顺序应为：

```text
0 REQUEST_INFORMATION
1 REQUEST_UPDATE_EXTENT
2 REQUEST_DATA
```

`GetLastRequestType()` 仍然返回最后一个 request，也就是 `REQUEST_DATA`。

## 为什么保留 LastRequest

前面 stage 已经有 `GetLastRequest()` 和 `GetLastRequestType()`。

本阶段不删除它们，而是在旁边增加 request history。

这样能保持旧接口可用，同时让学习者看到 executive 从“单 request”演进到“多阶段 request”的过程。

## 本阶段边界

本阶段刻意不做：

- 不实现真正的上游递归 request 传播。
- 不实现 `vtkStreamingDemandDrivenPipeline` 完整规则。
- 不根据 request key 自动跳过阶段。
- 不实现多输入、多输出的 extent 合并。
- 不改变现有时间戳缓存策略。

这些内容留给后续 pipeline 深化阶段。
