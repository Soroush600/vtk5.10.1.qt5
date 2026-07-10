# Stage 11 设计说明：Object Base

## 目标

Stage 11 在 Stage 10 的 Modified Time 基础上，引入 VTK 风格对象基类：

```text
vtkObjectBase
vtkObject
```

本阶段新增：

```text
New()
Delete()
Register()
UnRegister()
GetReferenceCount()
Modified()
GetMTime()
```

并让：

```text
vtkPolyDataAlgorithm
```

继承 `vtkObject`。

## 为什么 VTK 需要这个概念

真实 VTK 中，大多数核心对象都不是普通 C++ 栈对象，而是通过 VTK 自己的对象系统管理。

这个对象系统承担几件事：

```text
引用计数
统一 New/Delete 创建销毁风格
Modified Time
运行时类型信息
对象工厂
调试泄漏检测
事件观察者
```

Stage 11 只先实现最基础的两层：

```text
vtkObjectBase ：引用计数
vtkObject     ：Modified Time
```

这样后续 `vtkSmartPointer`、`ObjectFactory`、`Command/Observer` 都有基础。

## 主要变化

### `vtkObjectBase`

新增 `vtkObjectBase.h`。

保存：

```text
ReferenceCount
```

支持：

```text
New()
Register()
UnRegister()
Delete()
GetReferenceCount()
```

行为：

```text
New() 创建对象，引用计数为 1
Register() 引用计数 +1
UnRegister() 引用计数 -1
引用计数减到 0 时 delete this
Delete() 等价于 UnRegister()
```

### `vtkObject`

新增 `vtkObject.h`，继承 `vtkObjectBase`。

保存：

```text
MTime
```

支持：

```text
Modified()
GetMTime()
```

Stage 10 中 `MTime` 原本放在 `vtkPolyDataAlgorithm` 里。Stage 11 把它上移到 `vtkObject`，更接近真实 VTK 的设计。

### `vtkPolyDataAlgorithm`

现在继承：

```text
vtkObject
```

保留：

```text
BuildTime
ExecuteCount
Update()
GetOutput()
GetOutputPort()
```

但 `Modified()` 和 `GetMTime()` 来自 `vtkObject`。

### `vtkSphereSource` / `vtkPolyDataNormals`

新增：

```text
static New()
```

因此可以用 VTK 风格写法：

```text
vtkSphereSource* sphere = vtkSphereSource::New();
...
sphere->Delete();
```

## 这样设计的好处

- 把引用计数和 MTime 从具体算法类中抽出来。
- source/filter 更像真实 VTK 对象。
- 为下一阶段 `vtkSmartPointer` 做准备。
- 为后续对象工厂和 observer 做准备。
- 测试可以验证 `New/Delete/Register/UnRegister` 的基本语义。

## 做了哪些简化

Stage 11 暂时不实现：

```text
vtkTypeMacro
PrintSelf
运行时类型系统
DebugLeaks
线程安全引用计数
Weak pointer
对象工厂
observer 事件系统
所有类都继承 vtkObject
```

当前只有 algorithm 相关类开始进入对象系统。`vtkActor`、`vtkRenderer`、`vtkProperty` 等仍保持简单普通类，后续阶段再按需要扩展。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage11.cpp
```

它验证：

```text
vtkObjectBase 引用计数
vtkObject Modified Time
vtkSphereSource::New()/Delete()
pipeline 仍然可以执行
```

再看：

```text
MiniVTK/vtkObjectBase.h
MiniVTK/vtkObject.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkSphereSource.h
MiniVTK/vtkPolyDataNormals.h
```

最重要的变化是：

```text
vtkObjectBase
  -> vtkObject
  -> vtkPolyDataAlgorithm
  -> vtkSphereSource / vtkPolyDataNormals
```

