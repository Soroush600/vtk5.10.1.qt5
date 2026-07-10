# Stage 85 设计说明：Multiple Output Ports

## 目标

Stage 85 给 `vtkPolyDataAlgorithm` 加入多个输出端口对象，让算法可以表达：

```text
output port 0
output port 1
output port 2
```

这一阶段先让 `vtkAlgorithmOutput` 能记录 producer 和 port index，不急着实现每个端口对应不同输出数据对象。

## 为什么需要这个阶段

Stage 84 已经让算法输入端可以表达多个端口和多个连接。输出端目前仍然只有一个 `OutputPort` 成员，这会限制后续多输出算法。

真实 VTK 中，一个算法可以有多个输出端口，例如：

```text
一个算法输出主数据和辅助数据
一个 reader 同时输出几何和元数据
一个 filter 拆分数据到多个分支
```

所以需要先把 output port 从单个成员扩展为 vector。

## 主要设计

`vtkAlgorithmOutput` 新增：

```text
Producer
Index
SetProducer(producer, index)
GetProducer()
GetIndex()
```

`vtkPolyDataAlgorithm` 新增：

```text
std::vector<vtkAlgorithmOutput> OutputPorts
GetOutputPort()
GetOutputPort(port)
AddOutputPort()
GetNumberOfOutputPorts()
```

构造函数默认创建 port 0，所以旧代码仍然可以直接调用：

```text
algorithm.GetOutputPort()
```

## 这样设计的好处

- 输出端口也变成可扩展结构，和 Stage 84 的输入端口向量形成对应。
- `vtkAlgorithmOutput` 知道自己的端口号，后续连接到输入端口时可以追踪来源端口。
- 保留 `GetOutputPort()` 兼容接口，现有 pipeline 不需要修改。
- 为后续多输出数据对象、端口 information 和 reader factory 做准备。

## 做了哪些简化

Stage 85 暂时不实现：

```text
每个输出端口独立 vtkDataObject
输出端口 information
端口类型检查
多输出 reader/filter
输出端口删除
```

当前只实现：

```text
输出端口数量
按 index 查询输出端口
追加输出端口
vtkAlgorithmOutput 记录 producer 和 index
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage85.cpp
```

再看源码：

```text
MiniVTK/vtkAlgorithmOutput.h
MiniVTK/vtkPolyDataAlgorithm.h
```

这一阶段的重点是理解：多输出能力首先体现在端口对象上。真正让每个端口输出不同数据，是后续阶段的职责。
