# Stage 181 设计说明：Module Layout Notes

## 目标

Stage 181 加入一个模块布局说明对象：

```text
vtkModuleLayoutNotes
```

它把 MiniVTK 中已经出现的教学模块映射到 VTK 5 风格源码目录，帮助后续阅读真实 VTK 源码。

## 为什么这样设计

前 180 个 stage 已经覆盖对象模型、数据模型、pipeline、OpenGL 后端、IO、交互和调试工具。继续往后推进时，重点开始转向“如何阅读真实 VTK”。第一步是明确模块边界：

```text
一个类大概属于哪个模块？
真实 VTK 中应该去哪个目录找相近实现？
这些模块之间的职责边界是什么？
```

本阶段把这些信息写成一个可以测试的轻量类，而不是只放在散文文档里。

## 新增类

新增：

```text
vtkModuleLayoutNotes
```

核心接口：

```text
GetNumberOfModules()
GetModuleName(index)
GetVTKDirectory(index)
GetModuleRole(index)
BuildSummary()
```

## 方法

内部保存六个教学模块：

```text
CommonCore        -> Common/Core
CommonDataModel   -> Common/DataModel
FiltersCore       -> Filters/Core
RenderingOpenGL   -> Rendering/OpenGL
IO                -> IO
Interaction       -> Rendering/Core
```

每个模块都有中文职责说明。`BuildSummary()` 输出模块名、VTK 目录和职责，形成一份可读的模块地图。

## 这样做的好处

- 把 MiniVTK 类群和真实 VTK 源码目录建立对应关系。
- 后续写源码阅读指南时，可以复用这份结构化模块地图。
- 用测试保证关键模块、目录映射和中文说明不会丢失。
- 保持实现很小，不引入自动扫描和复杂依赖分析。

## 测试覆盖

测试验证：

- 模块数量为 6。
- 第一个模块是 `CommonCore`。
- `CommonCore` 映射到 `Common/Core`。
- 数据模型模块说明包含中文“数据对象”。
- 包含 `RenderingOpenGL` 模块。
- summary 包含 `RenderingOpenGL -> Rendering/OpenGL`。
- summary 包含 `Interaction -> Rendering/Core`。

## 和前面阶段的关系

Stage 1-180 已经逐步建立 MiniVTK 的主要概念。Stage 181 开始把这些概念按真实 VTK 源码模块重新组织：

```text
对象模型 -> Common/Core
数据集   -> Common/DataModel
算法管线 -> Filters/Core
OpenGL   -> Rendering/OpenGL
IO       -> IO
交互     -> Rendering/Core
```

## 本阶段边界

本阶段刻意不做：

- 不扫描文件系统。
- 不解析 C++ include。
- 不自动生成依赖图。
- 不保证和真实 VTK 模块系统完全一致。
- 不处理 VTK 版本之间的目录差异。

这些内容可以在后续 class hierarchy、source map 和阅读指南 stage 中继续扩展。
