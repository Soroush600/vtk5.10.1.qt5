# Stage 217 设计说明：OpenGL PolyData Mapper Source Reading

## 目标

Stage 217 新增 $(System.Collections.Hashtable.Class)，用于记录和演示 $(System.Collections.Hashtable.Topic)。

本阶段不追求实现真实 VTK 的完整内部逻辑，而是把源码阅读入口、阅读目标和推荐步骤固化成一个可以编译、可以测试的 MiniVTK 类。

`	ext
MiniVTK class: vtkOpenGLPolyDataMapperSourceReading
VTK class:     vtkOpenGLPolyDataMapper
Source path:   Rendering/vtkOpenGLPolyDataMapper.cxx
`

## 为什么这样设计

stage216 阅读拾取，本阶段回到 OpenGL mapper 核心。

真实 VTK 5.10.1 的源码层次较多，如果直接从完整源码开始读，很容易被宏、平台分支、兼容路径和历史包袱打断。这个阶段把阅读目标收束到一个类和一个核心源码入口，让学习者先建立最短路径。

本阶段重点：

`	ext
对照阅读 vtkOpenGLPolyDataMapper 的 buffer、shader 和绘制准备路径。
`

## 主要类

### $(System.Collections.Hashtable.Class)

保存四类信息：

- 本阶段阅读主题。
- 对应的 VTK 5.10.1 类名。
- 推荐源码入口。
- 从 MiniVTK 反向阅读 VTK 的步骤。

它提供：

`	ext
GetTopic()
GetVTKClass()
GetSourcePath()
GetGoal()
GetStep()
BuildSummary()
`

这样设计的目的，是让源码阅读计划不只存在于文档里，也能被 Demo 和 Tests 使用。

## 这样设计的好处

- 每个 stage 仍然是独立目录，保持可对比。
- 源码阅读入口可以被测试验证，避免文档和代码脱节。
- Demo 可以直接输出阅读摘要，适合课堂或自学回看。
- 后续可以把这些阅读类汇总成 VTK 5.10.1 源码导航表。

## 使用的方法

- **源码阅读类**：用一个小类保存主题、VTK 类名、路径和步骤。
- **中文教学文档**：把为什么读、读哪里、怎么读写清楚。
- **最小测试**：验证主题、类名、路径、步骤和摘要输出。
- **独立 stage 快照**：继续沿用 1-200 的物理独立目录策略。

## 推荐阅读顺序

先看：

`	ext
Demo/main.cpp
MiniVTK/vtkOpenGLPolyDataMapperSourceReading.h
Tests/test_stage217.cpp
`

再回到 VTK 5.10.1 源码中查找：

`	ext
Rendering/vtkOpenGLPolyDataMapper.cxx
`

## 本阶段边界

本阶段只建立 $(System.Collections.Hashtable.Topic) 的阅读入口，不实现真实 VTK 的完整内部行为。

下一阶段阅读 shader program 和 replacement。