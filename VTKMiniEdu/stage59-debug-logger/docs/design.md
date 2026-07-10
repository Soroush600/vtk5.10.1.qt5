# Stage 59 设计说明：Debug Logger

## 目标

Stage 59 新增：

```text
vtkDebugLogger
```

它用于记录教学版 MiniVTK 中的调试事件，例如 render、resource、pipeline 等分类日志。

## 为什么需要这个阶段

学习 VTK 源码时，一个常见困难是调用链很长：

```text
RenderWindow -> Renderer -> RenderPass -> Actor -> Mapper -> OpenGL resource
```

如果没有调试记录，很难观察一帧中到底发生了什么。Stage 59 先提供一个极简 logger，用来表达“按分类记录事件”的机制。

## 主要设计

新增文件：

```text
MiniVTK/vtkDebugLogger.h
```

核心结构：

```text
vtkDebugLogEntry
  Category
  Message
```

核心接口：

```text
Log(category, message)
GetNumberOfEntries()
GetNumberOfEntries(category)
GetEntry(index)
Clear()
```

## 这样设计的好处

- 可以按分类观察渲染、资源、管线事件。
- logger 是独立对象，不强行污染现有类。
- 后续 application shell 可以持有 logger，把高层流程记录下来。
- 实现很小，便于按需接入。

## 做了哪些简化

Stage 59 暂时不实现：

```text
日志级别
时间戳
文件输出
线程安全
全局单例
格式化字符串
```

当前只实现：

```text
内存中的日志条目
按分类计数
按索引读取
清空日志
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage59.cpp
```

再看源码：

```text
MiniVTK/vtkDebugLogger.h
```

这一阶段的重点是为复杂调用链提供可观察性，而不是构建完整日志系统。
