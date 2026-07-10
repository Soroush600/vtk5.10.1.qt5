# Stage 97 设计说明：Reference Count Trace

## 目标

Stage 97 给 `vtkObjectBase` 加入引用计数 trace 能力：

```text
SetReferenceCountLogger()
GetReferenceCountLogger()
```

当对象执行：

```text
Register()
UnRegister()
```

时，如果挂接了 `vtkDebugLogger`，就记录一条 `refcount` 分类日志：

```text
tracked-object Register count=2
tracked-object UnRegister count=1
```

## 为什么需要这个阶段

前面已经有：

```text
vtkObjectBase 引用计数
vtkSmartPointer / vtkNew
vtkDebugLogger
Object Debug Name
```

但引用计数变化仍然是“看不见”的。真实 VTK 源码里，理解对象生命周期非常重要，尤其是 factory、smart pointer、observer、pipeline 对象互相持有时。Stage 97 先做一个最小 trace，帮助学习者观察引用计数变化。

## 主要设计

`vtkObjectBase` 持有一个可选 logger：

```text
vtkDebugLogger* ReferenceCountLogger
```

`Register()` 递增计数后记录：

```text
<name> Register count=<count>
```

`UnRegister()` 递减计数后记录：

```text
<name> UnRegister count=<count>
```

`vtkObject` 覆盖 trace 名称来源：

```text
GetDebugNameForTrace()
```

如果对象设置了 debug name，日志使用 debug name；否则使用 `vtkObject`。

## 这样设计的好处

- trace 放在 `vtkObjectBase`，能覆盖所有引用计数对象。
- logger 是可选的，不影响默认对象生命周期。
- 和 Stage 96 的 debug name 配合后，日志可读性更好。
- 不引入全局状态，测试和阅读都更直接。

## 做了哪些简化

Stage 97 暂时不实现：

```text
全局引用计数 logger
对象创建 / 析构 trace
引用持有者记录
泄漏检测
线程安全
引用计数调用栈
```

当前只实现：

```text
对象局部 logger
Register trace
UnRegister trace
引用计数值输出
使用 debug name 作为可读对象名
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage97.cpp
```

再看源码：

```text
MiniVTK/vtkObjectBase.h
MiniVTK/vtkObject.h
MiniVTK/vtkDebugLogger.h
```

这一阶段的重点是理解：引用计数不是智能指针的附属功能，而是 VTK 对象模型的底层机制。trace 可以帮助你看清 `Register()` 和 `UnRegister()` 实际什么时候发生。
