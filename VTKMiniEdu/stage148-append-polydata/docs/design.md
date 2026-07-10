# Stage 148 设计说明：Append PolyData

## 目标

Stage 148 加入：

```text
vtkAppendPolyData
```

它从两个输入 `vtkPolyData` 读取点和三角形，并合并到一个输出 `vtkPolyData` 中。

## 为什么这样设计

Stage 147 的 `vtkTwoInputPolyDataFilter` 只证明了一个 filter 可以读取两个 input port。它只复制点，不处理 cell。

Stage 148 开始处理真正的几何合并问题：

```text
input0 points + input0 triangles
input1 points + input1 triangles
=> output points + output triangles
```

关键点是第二个输入的 cell id 必须偏移。

## 点 id 偏移

每个输入自己的 triangle 都引用本输入内部的 point id：

```text
input1 triangle: 0, 1, 2
```

但 append 后，input1 的点被追加到 input0 的点之后。如果 input0 有 3 个点，那么 input1 的 triangle 在输出中应该变成：

```text
3, 4, 5
```

因此 `vtkAppendPolyData` 在追加每个输入前记录：

```text
pointOffset = output.GetNumberOfPoints()
```

然后写 triangle 时加上偏移：

```text
outputTriangleId = inputTriangleId + pointOffset
```

## 输入读取方式

本阶段继续复用已有 pipeline 连接：

```text
GetInputConnection(port, 0)
-> GetProducer()
-> producer->GetOutput()
```

这样 `vtkAppendPolyData` 仍然是一个普通 `vtkPolyDataAlgorithm`，不需要新的执行框架。

## 输入时间戳

`vtkAppendPolyData` 覆盖：

```text
GetInputMTime()
```

它取两个输入数据 MTime 的最大值。任意输入更新后，append filter 都会被 demand-driven 规则判定为需要重新执行。

## 测试覆盖

本阶段测试验证：

- append filter 能连接两个输入。
- 输出点数等于两个输入点数之和。
- 输出 triangle 数等于两个输入 triangle 数之和。
- 第二个输入的 triangle id 会按第一个输入点数正确偏移。

## 本阶段边界

本阶段刻意不做：

- 不合并 quad、line、polygon 等其它 cell。
- 不复制 point data 和 cell data。
- 不支持任意数量输入。
- 不处理多连接同一 input port。
- 不去重重复点。

这些内容可以放到后续数据结构和 filter 深化阶段。
