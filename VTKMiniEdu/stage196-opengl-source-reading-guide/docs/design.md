# Stage 196 设计说明：OpenGL Source Reading Guide

## 目标

Stage 196 加入一个 VTK OpenGL 封装源码阅读指南：

```text
vtkOpenGLSourceReadingGuide
```

它用固定步骤描述阅读 VTK 5.10.1 OpenGL 渲染源码的顺序、类名、源码路径和每一步目标。

## 为什么这样设计

VTK 的 OpenGL 封装不是一个单独文件，而是分散在窗口、render window、renderer、mapper、shader 和 buffer 管理中。直接从 `vtkOpenGLPolyDataMapper.cxx` 开始读，很容易看见大量细节，却不知道入口在哪里。

本阶段把阅读路线固化为：

```text
窗口/context -> render window -> OpenGL mapper -> shader/uniform -> draw call
```

这样读者可以从“OpenGL 上下文如何建立”一路追到“几何数据如何最终发出 draw call”。

## 新增类

新增：

```text
vtkOpenGLSourceReadingGuide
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

当前路线包含五步：

```text
1. 窗口和 OpenGL context
   vtkWin32OpenGLRenderWindow
   Rendering/vtkWin32OpenGLRenderWindow.cxx

2. 渲染窗口入口
   vtkRenderWindow
   Rendering/vtkRenderWindow.cxx

3. OpenGL mapper
   vtkOpenGLPolyDataMapper
   Rendering/vtkOpenGLPolyDataMapper.cxx

4. shader 和 uniform
   vtkOpenGLPolyDataMapper
   Rendering/vtkOpenGLPolyDataMapper.cxx

5. draw call 发出点
   vtkOpenGLPolyDataMapper
   Rendering/vtkOpenGLPolyDataMapper.cxx
```

## 方法

内部保存一组 `Step`：

```text
Title
ClassName
SourcePath
Goal
```

`BuildSummary()` 将这些步骤输出成一段按顺序排列的文本，方便在测试、文档或调试窗口中复用。

## 这样做的好处

- 阅读顺序固定，不依赖临时记忆。
- 每一步都有类名和源码路径。
- 每一步都有明确阅读目标，避免陷入细节。
- 可以和 stage195 的 `vtkSourceMap` 配合使用。
- 代码很小，但能把源码学习路径变成可测试结构。

## 测试覆盖

测试验证：

- 阅读指南包含核心步骤。
- 第一步从窗口/context 开始。
- 第一步对应 `vtkWin32OpenGLRenderWindow`。
- OpenGL mapper 步骤指向 `Rendering/vtkOpenGLPolyDataMapper.cxx`。
- shader 步骤说明中包含 `shader`。
- summary 包含 `vtkOpenGLPolyDataMapper`。
- summary 包含 `draw call`。

## 和前面阶段的关系

Stage 195：

```text
vtkSourceMap -> 类到 VTK 5.10.1 源码文件的映射
```

Stage 196：

```text
vtkOpenGLSourceReadingGuide -> OpenGL 封装源码的阅读顺序
```

前者回答“这个类在哪个文件”，后者回答“这些文件应该按什么顺序读”。

## 本阶段边界

本阶段刻意不做：

- 不摘抄 VTK 源码。
- 不自动扫描源码。
- 不解析调用图。
- 不覆盖所有 OpenGL 后端类。
- 不讲平台无关窗口系统。
- 不讲现代 VTK 9 的 OpenGL2 后端。

当前目标仍然是围绕 VTK 5.10.1 的精简阅读路径。
