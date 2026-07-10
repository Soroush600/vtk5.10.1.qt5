# Stage 197 设计说明：Pipeline Source Reading Guide

## 目标

Stage 197 加入一个 VTK pipeline 源码阅读指南：

```text
vtkPipelineSourceReadingGuide
```

它用固定步骤描述阅读 VTK 5.10.1 pipeline 源码的顺序、类名、源码路径和每一步目标。

## 为什么这样设计

VTK pipeline 的难点不在某一个类，而在多个对象之间的协作：

```text
mapper 拉取输入
algorithm 触发 Update
executive 调度 request
information 传递元数据
data object 保存输出
```

如果只从某个 source 或 filter 开始读，很容易看到 `RequestData()`，却看不清它为什么被调用。本阶段把阅读路线固化为“从下游拉动上游”的顺序。

## 新增类

新增：

```text
vtkPipelineSourceReadingGuide
```

核心接口：

```text
GetNumberOfSteps()
GetStepTitle(index)
GetClassName(index)
GetSourcePath(index)
GetReadingGoal(index)
BuildSummary()
```

## 阅读步骤

当前路线包含六步：

```text
1. Algorithm 入口
   vtkAlgorithm
   Filtering/vtkAlgorithm.cxx

2. Executive 调度
   vtkExecutive
   Filtering/vtkExecutive.cxx

3. Request 阶段
   vtkDemandDrivenPipeline
   Filtering/vtkDemandDrivenPipeline.cxx

4. Information 数据
   vtkInformation
   Common/vtkInformation.cxx

5. DataObject 输出
   vtkDataObject
   Filtering/vtkDataObject.cxx

6. mapper pull
   vtkPolyDataMapper
   Rendering/vtkPolyDataMapper.cxx
```

## 方法

内部保存一组 `Step`：

```text
Title
ClassName
SourcePath
Goal
```

`BuildSummary()` 输出按顺序排列的阅读路线，便于测试、文档和调试工具复用。

## 这样做的好处

- 把 pipeline 的协作关系变成明确阅读顺序。
- 强调 mapper pull 模型，而不是孤立阅读 source/filter。
- 把 request 阶段作为重点：`REQUEST_INFORMATION`、`REQUEST_UPDATE_EXTENT`、`REQUEST_DATA`。
- 可以和 stage195 的 `vtkSourceMap` 配合使用。
- 代码很小，但能把源码学习路径变成可测试结构。

## 测试覆盖

测试验证：

- 阅读指南包含核心步骤。
- 第一步从 Algorithm 开始。
- 第一步对应 `vtkAlgorithm`。
- Executive 步骤指向 `Filtering/vtkExecutive.cxx`。
- Request 阶段目标中包含 `REQUEST_DATA`。
- summary 包含 `vtkInformation`。
- summary 包含 `mapper pull`。

## 和前面阶段的关系

Stage 95：

```text
vtkPipelineGraphDumper -> 输出 pipeline 图
```

Stage 175：

```text
vtkPipelineProfiler -> 测量 pipeline update 耗时
```

Stage 197：

```text
vtkPipelineSourceReadingGuide -> 给出 pipeline 源码阅读顺序
```

前两个偏运行时观察，本阶段偏源码阅读。

## 本阶段边界

本阶段刻意不做：

- 不摘抄 VTK 源码。
- 不自动解析调用图。
- 不覆盖所有 pipeline 子类。
- 不深入 streaming extent 的完整实现。
- 不讲并行 pipeline。
- 不讲现代 VTK 9 的 pipeline 差异。

当前目标是围绕 VTK 5.10.1 建立一条能读懂基础 pipeline 的最小路径。
