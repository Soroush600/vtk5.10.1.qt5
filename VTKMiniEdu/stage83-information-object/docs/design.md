# Stage 83 设计说明：Information Object

## 目标

Stage 83 加入极简 `vtkInformation`，让 request 不只保存一个类型枚举，还能携带 key-value 元信息：

```text
vtkPolyDataAlgorithm::Update()
  -> vtkExecutive::Update()
    -> vtkPipelineRequest(REQUEST_DATA)
      -> vtkInformation("request-name" = "REQUEST_DATA")
    -> vtkPolyDataAlgorithm::UpdateInternal()
      -> RequestData()
```

这一阶段先支持整数和字符串两类值。

## 为什么需要这个阶段

Stage 82 的 request 已经能表达“我要执行 REQUEST_DATA”，但真实 pipeline 中 request 往往还需要附带上下文。例如：

```text
request 名称
输出端口编号
输入端口编号
update extent
piece number
```

这些内容不适合都做成函数参数。`vtkInformation` 的意义就是提供一个统一的元信息容器，让 executive、algorithm 和后续 pipeline 组件可以通过 key-value 交换信息。

## 主要设计

新增 `vtkInformation`：

```text
SetInteger()
GetInteger()
SetString()
GetString()
Has()
Clear()
```

`vtkPipelineRequest` 新增：

```text
vtkInformation Information
GetInformation()
```

`vtkExecutive::Update()` 创建 `REQUEST_DATA` 时写入：

```text
request-name = REQUEST_DATA
```

## 这样设计的好处

- request 类型表达“做什么”，information 表达“带着什么上下文做”。
- 后续加入端口、extent、progress 等信息时，不需要不断扩展函数参数。
- `vtkInformation` 独立于 `vtkExecutive`，以后也可以挂到数据对象或算法端口上。
- 当前实现足够小，便于观察 VTK information object 的基本思想。

## 做了哪些简化

Stage 83 暂时不实现：

```text
vtkInformationKey
类型安全 key
vector value
object value
拷贝/合并策略
输入端口向量
多输出端口
update extent
```

当前只实现：

```text
字符串 key
int value
string value
request 持有 information
executive 写入 request-name
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage83.cpp
```

再看源码：

```text
MiniVTK/vtkInformation.h
MiniVTK/vtkExecutive.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPipelineRequest.h
```

这一阶段的重点是理解：`vtkInformation` 是 pipeline 内部交换元信息的容器。它不是几何数据，也不是算法输出，而是执行过程中的上下文。
