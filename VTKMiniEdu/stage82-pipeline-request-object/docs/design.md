# Stage 82 设计说明：Pipeline Request Object

## 目标

Stage 82 加入极简 `vtkPipelineRequest`，让 executive 调度算法时不再只是直接调用，而是带着明确的 request 类型：

```text
vtkPolyDataAlgorithm::Update()
  -> vtkExecutive::Update()
    -> vtkPipelineRequest(REQUEST_DATA)
    -> vtkPolyDataAlgorithm::UpdateInternal()
      -> RequestData()
```

这一阶段先实现 `REQUEST_DATA`，为后续 `vtkInformation` 和更多 request 类型铺路。

## 为什么需要这个阶段

Stage 81 已经把 `Update()` 调用放进 executive，但 executive 还不知道自己“为什么”要更新。真实 VTK 的 pipeline 使用 request 机制表达调度意图，例如：

```text
我要生成数据
我要传播元信息
我要更新 extent
我要报告进度
```

Stage 82 只取最核心的一种：`REQUEST_DATA`。它表示“执行数据生成”。

## 主要设计

新增 `vtkPipelineRequest`：

```text
RequestType
SetRequestType()
GetRequestType()
IsA("vtkPipelineRequest")
```

新增 request 类型常量：

```text
VTK_REQUEST_NONE
VTK_REQUEST_DATA
VTK_REQUEST_INFORMATION
```

`vtkExecutive` 保存最近一次 request：

```text
LastRequest
GetLastRequest()
GetLastRequestType()
```

当外部调用 `algorithm.Update()` 时，executive 会把 `LastRequest` 设置为 `REQUEST_DATA`，然后继续调用算法内部执行路径。

## 这样设计的好处

- 把“更新调用”变成“带语义的调度请求”。
- 后续可以在不改变外部 `Update()` API 的情况下扩展更多 request 类型。
- 测试可以直接观察 executive 最近调度的 request。
- 保持算法数据生成逻辑不变，阶段差异集中在 pipeline 调度层。

## 做了哪些简化

Stage 82 暂时不实现：

```text
vtkInformation
输入端口向量
多输出端口
update extent
request 传播链
算法按 request 分派多个方法
```

当前只实现：

```text
vtkPipelineRequest
REQUEST_DATA
executive 保存 LastRequest
Update 时记录 REQUEST_DATA
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage82.cpp
```

再看源码：

```text
MiniVTK/vtkPipelineRequest.h
MiniVTK/vtkExecutive.h
MiniVTK/vtkPolyDataAlgorithm.h
```

这一阶段的重点是理解：request 不是数据，它描述 pipeline 当前要执行的动作。`REQUEST_DATA` 是最常见的动作：真正生成输出数据。
