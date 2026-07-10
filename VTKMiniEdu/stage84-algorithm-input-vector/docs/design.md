# Stage 84 设计说明：Algorithm Input Vector

## 目标

Stage 84 给 `vtkPolyDataAlgorithm` 加入输入端口向量，让算法可以表达：

```text
port 0 -> connection 0
port 0 -> connection 1
port 2 -> connection 0
```

这一步先建立连接管理结构，不要求所有 filter 立刻消费多个输入。

## 为什么需要这个阶段

前面的算法大多只有一个 `InputConnection` 成员，这适合线性管线：

```text
source -> filter -> mapper
```

但后续要支持 append、merge、clip with function、多输入算法时，一个指针已经不够。VTK 使用“输入端口 + 每个端口上的连接列表”表达算法输入关系。

## 主要设计

`vtkPolyDataAlgorithm` 新增：

```text
SetInputConnection(input)
SetInputConnection(port, input)
AddInputConnection(port, input)
GetNumberOfInputPorts()
GetNumberOfInputConnections(port)
GetInputConnection(port, index)
```

内部存储为：

```text
std::vector<std::vector<vtkAlgorithmOutput*> > InputConnections
```

`vtkPolyDataNormals` 保持向后兼容：

```text
SetInputConnection(input) 仍然表示 port 0 的第一个连接
RequestData() 仍然只读取 port 0 / connection 0
```

## 这样设计的好处

- 先把连接结构放到算法基类里，避免每个 filter 重复维护输入连接。
- 保留旧 API，现有 demo 和 filter 不需要大改。
- 支持稀疏端口，便于后续给特定端口赋予特殊含义。
- 为多输入算法和 request/information 端口元数据打基础。

## 做了哪些简化

Stage 84 暂时不实现：

```text
vtkAlgorithmInputVector 类型
端口信息对象
输入数据对象向量
多输入 filter 行为
连接删除和重排
```

当前只实现：

```text
输入端口数量
每个端口上的连接数量
设置/追加/查询 vtkAlgorithmOutput*
vtkPolyDataNormals 迁移到端口 0 查询
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage84.cpp
```

再看源码：

```text
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyDataNormals.h
```

这一阶段的重点是理解：多输入能力首先是“管线连接结构”的能力。算法是否真正使用多个输入，是后续 filter 语义的问题。
