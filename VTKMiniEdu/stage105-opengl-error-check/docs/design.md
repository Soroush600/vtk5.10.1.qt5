# Stage 105 设计说明：OpenGL Error Check

## 目标

Stage 105 新增 `vtkOpenGLErrorChecker`，为 OpenGL 后端提供一个统一的错误检查和日志入口。

这一阶段新增的核心能力是：

```text
记录 OpenGL 错误码
格式化 GL_INVALID_ENUM / GL_INVALID_OPERATION 等错误名
记录发生错误的后端操作名
把错误写入 vtkDebugLogger
mapper 在资源准备前后执行错误检查
```

这个阶段仍然不直接依赖真实 OpenGL context。`vtkOpenGLErrorChecker` 先提供教学版记录和检查接口，后续可以把 `CheckNoError()` 内部替换为真实 `glGetError()`。

## 为什么这样设计

OpenGL 是状态机。很多错误不会在 C++ 编译期暴露，而是在运行时由 OpenGL error flag 表达，例如：

```text
GL_INVALID_ENUM
GL_INVALID_VALUE
GL_INVALID_OPERATION
GL_OUT_OF_MEMORY
```

如果 mapper、texture、buffer、shader 各自随手检查错误，调试信息会分散，后续很难知道：

```text
哪个后端操作之后出错
错误码对应什么含义
错误是否被记录到统一日志
一帧渲染中检查了哪些关键边界
```

Stage 105 先建立一个很小的集中对象，让 OpenGL 后端拥有统一错误入口。

## 主要接口

```text
vtkOpenGLErrorChecker::SetLogger(logger)
vtkOpenGLErrorChecker::CheckNoError(operation)
vtkOpenGLErrorChecker::RecordError(code, operation)
vtkOpenGLErrorChecker::Clear()
vtkOpenGLErrorChecker::HasError()
vtkOpenGLErrorChecker::GetLastErrorCode()
vtkOpenGLErrorChecker::GetLastOperation()
vtkOpenGLErrorChecker::GetLastErrorMessage()
vtkOpenGLErrorChecker::GetCheckCount()
vtkOpenGLPolyDataMapper::GetOpenGLErrorChecker()
```

`RecordError()` 用于测试和后续内部封装实际错误。它会保存错误码、操作名和格式化消息，并写入 `vtkDebugLogger`。

`CheckNoError()` 目前只增加检查计数并返回当前状态。后续接入真实 OpenGL 时，可以在这里调用 `glGetError()`。

## Mapper 中的接入点

`vtkOpenGLPolyDataMapper::PrepareModernResources()` 增加两个检查点：

```text
PrepareModernResources.begin
PrepareModernResources.end
```

这两个点覆盖一帧 mapper 资源准备的外边界：

```text
OpenGL state apply
buffer build
VAO bind
shader build
uniform apply
```

后续阶段可以继续在 texture upload、FBO bind、draw call 前后加入更细粒度检查。

## 目前没有做什么

本阶段没有直接调用真实 OpenGL：

```text
不调用 glGetError()
不清空真实 OpenGL error flag
不区分 debug / release 策略
不把错误升级为异常
不阻断 render 流程
```

这样做是为了保持源码可读。先让错误检查对象边界稳定，再逐步接入真实 OpenGL。

## 测试方法

测试覆盖：

```text
新建 checker 没有错误
RecordError() 能保存错误码和操作名
错误消息包含 GL_INVALID_OPERATION 等可读名称
错误会写入 vtkDebugLogger
Clear() 能恢复无错误状态
mapper PrepareModernResources() 会执行错误检查
mapper 暴露的 checker 可以记录后端错误
```

## 和真实 VTK 的对应关系

真实 VTK 的 OpenGL 后端需要在很多位置处理 OpenGL 状态错误。Stage 105 对应的是这个调试思想的缩小版：

```text
OpenGL 调用之后检查错误
把错误和具体后端操作关联起来
把调试信息集中到日志系统
让 mapper / texture / FBO / shader 都能复用同一套错误检查入口
```

这个阶段的价值不是捕获真实 GPU 错误，而是为后续 OpenGL 封装建立统一的可观察边界。
