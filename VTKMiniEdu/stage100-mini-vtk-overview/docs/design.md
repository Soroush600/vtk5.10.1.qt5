# Stage 100 设计说明：Mini VTK Overview

## 目标

Stage 100 是 1-100 的收束阶段。

这个阶段只新增一个很小的 `vtkMiniVTKOverview`，并补充总结文档。它不再扩展新的渲染能力，而是把前面已经完成的内容整理成四条主线：

```text
rendering
data-model
pipeline
debug-application
```

## 为什么需要这个阶段

前 99 个 stage 已经覆盖了很多局部机制：

```text
Win32 OpenGL 窗口
Renderer / Actor / Mapper
OpenGL state / buffer / shader
PolyData / CellArray / DataArray
Algorithm / Executive / Request / Information
Reader / Writer / SceneLoader
Logger / Timer / GraphDumper
MiniApplication
```

如果只按 stage 顺序阅读，容易看到很多“点”，但不容易看到 VTK 风格系统的整体结构。Stage 100 用一个总览阶段把这些点连成面。

## 四条主线

### 渲染主线

```text
render window -> renderer -> prop -> mapper -> OpenGL
```

这条线解释一个 3D 对象如何从场景对象变成 OpenGL 绘制命令。

建议回看：

```text
stage01-08
stage21-30
stage41-51
stage61-70
```

### 数据模型主线

```text
polydata -> points/cells -> data arrays
```

这条线解释几何数据、拓扑单元和属性数组如何组织。

建议回看：

```text
stage31-38
stage52-57
stage71-80
```

### 管线主线

```text
algorithm -> executive -> request -> output port
```

这条线解释数据如何按需更新，算法之间如何连接，缓存如何生效。

建议回看：

```text
stage09-10
stage81-89
stage95
```

### 调试与应用主线

```text
logger -> timer -> graph dump -> scene/application
```

这条线解释如何把教学版 MiniVTK 变成可观察、可加载、可配置的小应用。

建议回看：

```text
stage59-60
stage90-100
```

## 主要设计

`vtkMiniVTKOverview` 只提供：

```text
GetStageNumber()
GetTopicCount()
GetTopicName(index)
BuildSummary()
```

它不是运行时核心对象，而是一个可测试的教学总览对象。测试会验证：

```text
四条主线名称稳定
summary 包含关键流程
pipeline graph dump 仍能输出 debug name 和 edge
mini application 仍能解析命令行
```

## 这样设计的好处

- Stage 100 不引入大功能，避免让源码在最后阶段失控。
- 总览内容可测试，不只是文档口头描述。
- 保留 stage99 的完整应用入口，作为 1-100 的最终可运行版本。
- 给后续 101+ 的方向留下清晰分叉点。

## 后续可以怎么继续

如果继续 101+，建议不要再横向堆功能，而是分专题分支：

```text
OpenGL 深化：纹理、FBO、离屏渲染、selection pass
数据模型深化：structured data、image data、unstructured grid
管线深化：完整 information key、streaming、多输入 filter
应用深化：多文件场景、属性面板、交互式调试视图
```

这一阶段的重点是理解：MiniVTK 已经具备一个 VTK 风格系统的骨架。后续学习应围绕主线深入，而不是把所有 VTK 功能都塞进一个教学仓库。
