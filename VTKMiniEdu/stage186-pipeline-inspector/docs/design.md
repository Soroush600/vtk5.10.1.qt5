# Stage 186 设计说明：Pipeline Inspector

## 目标

Stage 186 加入一个管线检查器：

```text
vtkPipelineInspector
```

它用手工登记的方式记录 pipeline 节点、输入端口数、输出端口数和节点之间的连接关系。

## 为什么这样设计

真实 VTK 的 pipeline 涉及 algorithm、executive、output port、input connection、request 和 information。直接看真实源码时，连接关系常常藏在对象内部。

本阶段先提供一个很小的 inspector：

```text
Node(name, inputs, outputs)
Connection(producer, outputPort, consumer, inputPort)
```

用它可以把 `source -> filter -> mapper` 的结构显式打印出来。

## 新增类

新增：

```text
vtkPipelineInspector
```

核心接口：

```text
AddNode(name, inputPorts, outputPorts)
AddConnection(producerName, outputPort, consumerName, inputPort)
GetNumberOfNodes()
GetNumberOfConnections()
GetNodeName(index)
GetInputPortCount(nodeName)
GetOutputPortCount(nodeName)
BuildReport()
```

## 方法

内部保存两类记录：

```text
Node:
  Name
  InputPorts
  OutputPorts

Connection:
  ProducerName
  OutputPort
  ConsumerName
  InputPort
```

`BuildReport()` 输出节点端口数量和连接边：

```text
vtkSphereSource inputs=0 outputs=1
vtkSphereSource[0] -> vtkPolyDataNormals[0]
```

## 这样做的好处

- 把 pipeline 的端口和连接关系变成可读文本。
- 不依赖真实 executive 遍历，测试简单稳定。
- 为后续源码阅读、graph dump 和调试命令做准备。
- 让读者先理解端口连接模型，再去看真实 VTK 的 demand-driven pipeline。

## 测试覆盖

测试验证：

- 新 inspector 初始没有节点。
- 能保存三个 pipeline 节点。
- 能保存两条连接。
- 能按顺序读取节点名。
- 能查询指定节点的输入/输出端口数。
- report 包含 `vtkSphereSource[0] -> vtkPolyDataNormals[0]`。
- report 包含 mapper 的端口数量。

## 和前面阶段的关系

Stage 81-90 已经逐步拆解 executive、request、information、端口和 reader factory。

Stage 186 把这些概念重新收束为一个可读检查器：

```text
Algorithm / Port / Connection -> PipelineInspector report
```

## 本阶段边界

本阶段刻意不做：

- 不自动遍历真实 `vtkPolyDataAlgorithm`。
- 不读取 `vtkExecutive` 的 request 历史。
- 不输出 DOT 图。
- 不检测环。
- 不处理多输出数据对象细节。

这些内容可以在后续源码阅读和图导出阶段继续扩展。
