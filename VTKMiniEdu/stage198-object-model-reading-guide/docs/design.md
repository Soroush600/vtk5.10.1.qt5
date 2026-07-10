# Stage 198 设计说明：Object Model Reading Guide

## 目标

Stage 198 加入一个 VTK object、factory、observer 源码阅读指南：

```text
vtkObjectModelReadingGuide
```

它用固定步骤描述阅读 VTK 5.10.1 对象模型源码的顺序、类名、源码路径和每一步目标。

## 为什么这样设计

VTK 的对象模型是很多机制的基础：

```text
引用计数
Modified time
observer/event
factory override
command callback
```

如果直接从某个渲染类或算法类开始读，很容易反复遇到 `New()`、`Delete()`、`Modified()`、`InvokeEvent()`，但不知道它们的底层约定。本阶段先把对象模型单独拎出来读。

## 新增类

新增：

```text
vtkObjectModelReadingGuide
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
1. 引用计数根类
   vtkObjectBase
   Common/vtkObjectBase.cxx

2. 事件和 observer
   vtkObject
   Common/vtkObject.cxx

3. factory 对象创建
   vtkObjectFactory
   Common/vtkObjectFactory.cxx

4. 命令基类
   vtkCommand
   Common/vtkCommand.cxx

5. 回调命令
   vtkCallbackCommand
   Common/vtkCallbackCommand.cxx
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

- 把 VTK 对象模型从 rendering/pipeline 里分离出来阅读。
- 先理解生命周期，再理解事件，再理解 factory 和 callback。
- 每一步都有源码路径和明确目标。
- 可以和 stage195 的 `vtkSourceMap` 配合使用。
- 代码结构和 stage196、stage197 保持一致，便于对比。

## 测试覆盖

测试验证：

- 阅读指南包含核心步骤。
- 第一步是 `vtkObjectBase`。
- `vtkObjectBase` 指向 `Common/vtkObjectBase.cxx`。
- `vtkObject` 的阅读目标包含 observer。
- 第三步包含 `vtkObjectFactory`。
- summary 包含 factory。
- summary 包含 `vtkCallbackCommand`。

## 和前面阶段的关系

Stage 11：

```text
vtkObjectBase / vtkObject -> MiniVTK 对象基类
```

Stage 87-88：

```text
ProgressEvent / ErrorEvent -> observer 事件机制
```

Stage 198：

```text
vtkObjectModelReadingGuide -> 回到 VTK 5.10.1 源码阅读对象系统
```

本阶段把前面已经实现过的 MiniVTK 对象机制，映射回真实 VTK 源码中的阅读顺序。

## 本阶段边界

本阶段刻意不做：

- 不摘抄 VTK 源码。
- 不解释所有 VTK 宏。
- 不实现完整 factory override。
- 不讲 wrapper 生成系统。
- 不讲跨语言绑定。
- 不覆盖所有 command 子类。

当前目标是给出最小但可执行的对象模型源码阅读路径。
