# Stage 199 设计说明：MiniVTK Architecture Book

## 目标

Stage 199 加入一个 MiniVTK 架构书目录：

```text
vtkMiniVTKArchitectureBook
```

它把 1-199 阶段中分散出现的架构主题整理成可查询章节，方便按主题回看相关 stage。

## 为什么这样设计

前面 stage 已经覆盖了很多 VTK 主题：

```text
对象模型
数据模型
pipeline
rendering
OpenGL 封装
交互和 widget
测试与调试
源码阅读
```

如果只按阶段顺序阅读，能看到概念如何演化；但当需要复习某个架构主题时，还需要一个“按主题组织”的入口。本阶段就是这个入口。

## 新增类

新增：

```text
vtkMiniVTKArchitectureBook
```

核心接口：

```text
GetNumberOfChapters()
GetChapterTitle(index)
HasChapter(titleOrKey)
GetStageRange(titleOrKey)
GetChapterSummary(titleOrKey)
BuildTableOfContents()
```

## 章节结构

当前包含八章：

```text
对象模型          stage11-stage20
数据模型          stage31-stage60
Pipeline          stage61-stage89
Rendering         stage01-stage30
OpenGL 封装       stage21-stage30
交互与 Widget     stage41-stage57
测试与调试        stage185-stage194
源码阅读          stage195-stage198
```

每章保存：

```text
Key
Title
StageRange
Summary
```

## 方法

`BuildTableOfContents()` 输出一个简短目录：

```text
1. 对象模型 (stage11-stage20) - ...
2. 数据模型 (stage31-stage60) - ...
...
```

查询接口支持使用章节 key 或中文标题，例如：

```text
GetStageRange("Pipeline")
HasChapter("OpenGL 封装")
```

## 这样做的好处

- 从“按 stage 阅读”补充为“按架构主题阅读”。
- 能快速找到某个主题对应的阶段范围。
- 结构化目录可测试，避免文档索引漂移。
- 为 stage200 的最终总览做准备。
- 保持代码很小，不取代每个 stage 的中文设计文档。

## 测试覆盖

测试验证：

- 架构书包含核心章节。
- 第一章从对象模型开始。
- 包含 OpenGL 封装章节。
- Pipeline 章节能映射到 `stage61-stage89`。
- Rendering 章节摘要包含 Renderer。
- 目录包含源码阅读。
- 目录包含 `stage195-stage198`。

## 和前面阶段的关系

Stage 195：

```text
vtkSourceMap -> MiniVTK 类到 VTK 5.10.1 源码文件
```

Stage 196-198：

```text
OpenGL / Pipeline / Object Model 阅读指南
```

Stage 199：

```text
vtkMiniVTKArchitectureBook -> 按架构主题组织 MiniVTK 学习路径
```

它把 195-198 的源码阅读主题和更早的功能构建 stage 汇总到一个目录里。

## 本阶段边界

本阶段刻意不做：

- 不生成完整书稿。
- 不复制每个 stage 的设计文档。
- 不自动扫描目录生成章节。
- 不写 HTML/PDF。
- 不替代 `docs/200-stage-roadmap.md`。

完整总结会留给 stage200。
