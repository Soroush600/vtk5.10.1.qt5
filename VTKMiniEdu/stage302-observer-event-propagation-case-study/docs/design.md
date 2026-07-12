# Stage 302 设计说明：ObserverEventPropagationCaseStudy

## 目标

Stage 302 新增 $(@{Num=302; Dir=stage302-observer-event-propagation-case-study; Slug=observer-event-propagation-case-study; Class=vtkObserverEventPropagationCaseStudy; Title=ObserverEventPropagationCaseStudy; Description=围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。; Category=真实源码对照案例}.Class)，对应第四卷路线中的“真实源码对照案例”主题。

本阶段目标：

`	ext
围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。
`

## 为什么这样设计

stage301-400 的重点不是继续堆普通功能，而是把 MiniVTK 变成一个可以检索、验证、回放和成体系学习 VTK 5.10.1 的源码阅读实验室。

本阶段仍然保持教学优先：

- 不追求完整 VTK 兼容。
- 不把多个主题塞进一个 stage。
- 不共享前后 stage 源码。
- 让 Demo 和 Tests 都能直接证明本阶段新增主题存在。

## 主要类

### $(@{Num=302; Dir=stage302-observer-event-propagation-case-study; Slug=observer-event-propagation-case-study; Class=vtkObserverEventPropagationCaseStudy; Title=ObserverEventPropagationCaseStudy; Description=围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。; Category=真实源码对照案例}.Class)

这是当前阶段的教学入口类，保存：

- stage 编号。
- 阶段标题。
- 所属专题。
- 路线图中的中文目标描述。
- 当前阶段的学习点。

它提供：

`	ext
GetStageNumber()
GetTitle()
GetCategory()
GetDescription()
GetStudyPoint()
BuildSummary()
`

## 这样设计的好处

- 每个阶段都有可以编译和测试的新增类。
- 路线图条目进入源码、Demo 和测试。
- 后续可以在同名类上继续补充真实实现。
- 保持 1-300 已经形成的独立 stage 学习方式。

## 使用的方法

- **路线图驱动**：从 docs/400-stage-roadmap.md 的阶段条目生成代码和文档。
- **最小教学类**：先固定类名、主题和边界，再逐步填入真实逻辑。
- **测试固化**：用测试验证 stage 编号、专题、描述和摘要输出。
- **中文说明**：每个 stage 的设计文档和 PPT 都使用中文。

## 推荐阅读顺序

`	ext
Demo/main.cpp
MiniVTK/vtkObserverEventPropagationCaseStudy.h
Tests/test_stage302.cpp
docs/design.md
docs/stage-ppt.html
`

## 本阶段边界

本阶段先建立 $(@{Num=302; Dir=stage302-observer-event-propagation-case-study; Slug=observer-event-propagation-case-study; Class=vtkObserverEventPropagationCaseStudy; Title=ObserverEventPropagationCaseStudy; Description=围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。; Category=真实源码对照案例}.Class) 的教学骨架和验证入口。真实 VTK 级别的完整功能可在后续迭代中继续加深。