# Stage 200 设计说明：MiniVTK Final Overview

## 目标

Stage 200 加入一个最终总览类：

```text
vtkMiniVTKFinalOverview
```

它把 1-200 阶段压缩成几个可查询的学习卷，并给出后续专题方向。这个阶段不是继续增加渲染功能，而是给整个 MiniVTK 学习框架收口。

## 为什么这样设计

MiniVTK 的目标一直不是复刻完整 VTK，而是用足够少的源码帮助阅读 VTK 5.10.1：

```text
窗口和 OpenGL 上下文
Renderer / Actor / Mapper
数据对象和 pipeline
对象系统和事件
交互、widget、选择
渲染资源、调试和测试
源码阅读路径
```

到 stage200 时，代码已经覆盖这些核心主题。继续堆新类会降低可读性，因此本阶段把内容按学习目标重新归档，形成一个终点索引。

## 新增类

新增：

```text
vtkMiniVTKFinalOverview
```

核心接口：

```text
GetCompletedStageCount()
GetMainGoal()
GetNumberOfVolumes()
GetVolumeTitle(index)
GetVolumeStageRange(index)
GetVolumeSummary(index)
GetNumberOfFutureDirections()
GetFutureDirection(index)
BuildSummary()
```

## 分卷结构

当前总览分成四卷：

```text
基础 3D 窗口与 OpenGL 封装        stage01-stage60
数据模型、pipeline 与交互扩展      stage61-stage120
高级渲染、调试和应用框架           stage121-stage180
源码阅读闭环                       stage181-stage200
```

这样划分的重点不是精确等分 stage，而是按学习路径归纳主题。

## 后续专题

总览类保留四个后续方向：

```text
继续阅读 VTK 5.10.1 Rendering 源码
对照 MiniVTK 扩展现代 OpenGL backend
把 pipeline/request 机制拆成更细专题
补充真实文件格式和测试基准
```

这些方向适合在 200 阶段之后作为专题工程继续展开，而不是混进当前的基础教学骨架。

## 这样做的好处

- 用一个很小的类总结 200 个 stage，避免新读者迷失在目录数量里。
- 把“按 stage 演进阅读”和“按主题复习阅读”连接起来。
- 明确 MiniVTK 的能力边界，避免误解为完整 VTK 替代品。
- 给后续专题留入口，但不让 stage200 继续膨胀。
- 总览内容可测试，README 和路线图不容易与代码脱节。

## 测试覆盖

测试验证：

- 完成阶段数为 200。
- 主目标包含“精简”。
- 总览至少包含四个分卷。
- 第一卷范围为 `stage01-stage60`。
- 最后一卷包含“源码阅读”。
- 后续专题包含 VTK 5.10.1 源码阅读。
- `BuildSummary()` 包含 `stage181-stage200` 和“后续专题”。

## 和前面阶段的关系

Stage 195-198：

```text
源码地图与 OpenGL / Pipeline / Object Model 阅读指南
```

Stage 199：

```text
vtkMiniVTKArchitectureBook -> 按架构主题组织学习路径
```

Stage 200：

```text
vtkMiniVTKFinalOverview -> 对 1-200 阶段做最终总览和后续方向归纳
```

它是 1-200 阶段的收束点。

## 本阶段边界

本阶段刻意不做：

- 不新增真实渲染 backend。
- 不自动扫描所有 stage 目录。
- 不生成 PDF 或网页书稿。
- 不替代每个 stage 的 `docs/design.md`。
- 不把 MiniVTK 扩展成完整 VTK。
