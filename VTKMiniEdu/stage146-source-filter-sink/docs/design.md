# Stage 146 设计说明：Source / Filter / Sink

## 目标

Stage 146 明确 pipeline 中三类算法角色：

```text
Source  无输入，有输出
Filter  有输入，有输出
Sink    有输入，无输出
```

前面阶段已经有 input port、output port、executive 和 request，但还没有把算法在 pipeline 中的角色说清楚。本阶段只增加角色识别，不引入新的渲染或数据结构。

## 为什么这样设计

学习 VTK pipeline 时，先分清算法角色很重要：

- source 负责产生数据，例如 sphere source、reader。
- filter 负责接收数据并生成新数据，例如 clean、clip、contour。
- sink 负责消费数据，例如 writer、某些分析器或终端执行节点。

真实 VTK 中这些角色通常由类的输入输出端口数量和具体子类语义共同决定。MiniVTK 本阶段采用最小结构规则，让学习者先看懂端口关系。

## 新增接口

`vtkPolyDataAlgorithm` 新增：

```text
IsSourceAlgorithm()
IsFilterAlgorithm()
IsSinkAlgorithm()
GetAlgorithmRoleName()
GetNumberOfInputConnectionsTotal()
SetNumberOfOutputPorts()
```

其中 `SetNumberOfOutputPorts(0)` 主要用于教学测试 sink。它让一个算法可以表达“只消费输入，不产出 PolyData 输出”。

## 角色判断规则

当前规则很直接：

```text
输入连接总数 == 0 且输出端口数 > 0  => source
输入连接总数 > 0  且输出端口数 > 0  => filter
输入连接总数 > 0  且输出端口数 == 0 => sink
```

如果不符合这三类，就返回通用：

```text
algorithm
```

这样保留了未连接算法或特殊算法的表达空间。

## 和前面阶段的关系

Stage 143-145 重点解释：

```text
request 顺序
时间戳
demand-driven 执行判断
```

Stage 146 开始补充 pipeline 图中的“节点类型”。有了 source/filter/sink，后续做多输入 filter、append filter、pass-through filter 时，读者能更容易判断每个节点在 pipeline 中的位置。

## 测试覆盖

本阶段测试验证：

- 无输入、有输出的算法识别为 source。
- 有输入、有输出的算法识别为 filter。
- 有输入、无输出的算法识别为 sink。
- sink 不再暴露 output port。
- 三类角色返回对应的角色名。

## 本阶段边界

本阶段刻意不做：

- 不实现真实 writer。
- 不让 mapper 参与 pipeline sink。
- 不增加新的 executive request 类型。
- 不处理多输出端口的复杂角色组合。

这些内容留给后续阶段继续展开。
