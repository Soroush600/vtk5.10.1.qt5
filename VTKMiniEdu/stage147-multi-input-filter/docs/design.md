# Stage 147 设计说明：Multi Input Filter

## 目标

Stage 147 加入一个最小双输入 filter：

```text
vtkTwoInputPolyDataFilter
```

它可以从两个 input port 读取上游 `vtkPolyData`，并把两个输入的点复制到自己的输出中。

本阶段关注的是 pipeline 结构，不关注复杂几何合并。

## 为什么这样设计

前面阶段已经有：

```text
SetInputConnection(port, outputPort)
GetInputConnection(port, index)
```

但测试和示例主要围绕单输入算法。真实 VTK 中很多 filter 都需要多个输入，例如：

```text
append
boolean operation
probe
resample with source
```

所以本阶段先用一个极小的双输入 filter 说明：一个算法节点可以有多个 input port，每个 port 可以连接不同的上游 producer。

## 新增类

新增：

```text
vtkTwoInputPolyDataFilter
```

它继承自：

```text
vtkPolyDataAlgorithm
```

核心方法：

```text
GetInputPointCount(port)
```

这个方法记录最近一次 `RequestData()` 中读到的输入点数，方便测试和学习者观察两个输入是否都参与了执行。

## 输入读取方式

本阶段没有引入新的 pipeline 数据结构，而是直接复用已有连接对象：

```text
vtkAlgorithmOutput
```

读取流程是：

```text
GetInputConnection(port, 0)
-> GetProducer()
-> producer->GetOutput()
```

这能让读者看到 VTK pipeline 里常见的关系：

```text
consumer 的 input connection 指向 producer 的 output port
```

## 输入时间戳

`vtkTwoInputPolyDataFilter` 覆盖：

```text
GetInputMTime()
```

它会取两个输入数据 MTime 的最大值。

这样 demand-driven 判断可以继续使用上一阶段的规则：

```text
如果任意输入比当前执行时间更新，则 filter 需要重新执行。
```

## 输出策略

本阶段只复制点：

```text
input0 points + input1 points -> output points
```

暂时不复制 triangle、line、attribute array。原因是本节目标是讲清多输入端口，而不是实现完整 polydata append。完整几何合并会放到后续 `vtkAppendPolyData`。

## 测试覆盖

本阶段测试验证：

- 双输入 filter 可以连接 port 0 和 port 1。
- 连接后输入端口数量为 2。
- 双输入 filter 会被识别为 filter。
- `RequestData()` 能读取第一个输入点数。
- `RequestData()` 能读取第二个输入点数。
- 输出点数等于两个输入点数之和。

## 本阶段边界

本阶段刻意不做：

- 不实现完整 `vtkAppendPolyData`。
- 不合并 cell 拓扑。
- 不修正第二个输入的 cell id 偏移。
- 不处理多连接同一 input port 的场景。
- 不引入复杂的上游递归调度。

这些内容留给后续 stage 分别展开。
