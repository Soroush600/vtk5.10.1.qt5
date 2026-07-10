# Stage 95 设计说明：Pipeline Graph Dump

## 目标

Stage 95 加入 `vtkPipelineGraphDumper`，把一段 pipeline 连接关系导出成文本。

示例输出：

```text
nodes=3
node0 outputs=1 inputs=2
node1 outputs=1 inputs=0
node2 outputs=1 inputs=0
edge node1:0 -> node0:0
edge node2:0 -> node0:1
```

这个阶段不执行 pipeline，也不读取数据内容，只观察算法之间的连接关系。

## 为什么需要这个阶段

前面的阶段已经有：

```text
vtkAlgorithmOutput
多个 input port
多个 output port
vtkExecutive
pipeline debug trace
```

但 debug trace 更偏“运行时发生了什么”，不容易直接看出“谁连着谁”。Stage 95 用文本图把 producer、input port、output port 显式列出来，帮助学习者理解 VTK pipeline 的拓扑结构。

## 主要设计

`vtkPipelineGraphDumper` 提供一个静态入口：

```text
static std::string Dump(vtkPolyDataAlgorithm* root)
```

它从 `root` 开始，沿着 `GetInputConnection(port, index)` 向上游遍历 producer。

遍历时给每个算法分配稳定编号：

```text
root -> node0
root 的第一个上游 producer -> node1
root 的第二个上游 producer -> node2
```

每条边记录：

```text
producer node id
producer output port
consumer node id
consumer input port
```

## 这样设计的好处

- 不需要全局 pipeline registry，源码短且容易读。
- 只依赖已有的 input/output port 信息，不引入新连接模型。
- 文本输出便于测试，也便于复制到文档中分析。
- 和 Stage 89 的 debug trace 互补：trace 看调度过程，graph dump 看拓扑结构。

## 做了哪些简化

Stage 95 暂时不实现：

```text
DOT / Graphviz 输出
算法类名自动输出
对象 debug name
consumer 反向索引
全局 pipeline 图
循环检测之外的复杂图分析
```

当前只实现：

```text
从指定 root 向上游遍历
输出 node 数量
输出每个 node 的 input/output port 数
输出 producer output port 到 consumer input port 的边
空 root 输出 nodes=0
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage95.cpp
```

再看源码：

```text
MiniVTK/vtkPipelineGraphDumper.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkAlgorithmOutput.h
```

这一阶段的重点是理解：VTK pipeline 的连接不是“对象直接调用对象”这么简单，而是通过 output port 和 input port 形成一张可以被遍历和调试的图。
