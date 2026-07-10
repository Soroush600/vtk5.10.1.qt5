# Stage 12 设计说明：Smart Pointer

## 目标

Stage 12 在 Stage 11 的对象基类基础上，引入两个 VTK 风格对象持有工具：

```text
vtkSmartPointer
vtkNew
```

目标是减少手写：

```text
Delete()
```

并展示它们如何和引用计数配合。

## 为什么 VTK 需要这个概念

Stage 11 中，对象生命周期需要手动管理：

```text
vtkSphereSource* sphere = vtkSphereSource::New();
...
sphere->Delete();
```

这种写法容易出现：

```text
忘记 Delete()
提前 Delete()
异常或提前返回导致泄漏
多个对象共享时引用计数错误
```

VTK 使用引用计数对象系统，因此需要能自动 `Register()` / `UnRegister()` 的智能指针工具。

Stage 12 引入两个常见用法：

```text
vtkSmartPointer<T> ：可拷贝、可共享所有权
vtkNew<T>          ：栈上持有一个 New 出来的对象，离开作用域自动 Delete
```

## 主要变化

### `vtkSmartPointer`

新增 `vtkSmartPointer.h`。

本阶段支持：

```text
默认构造
拷贝构造
赋值
析构
Take()
GetPointer()
operator->
operator bool
```

最重要的规则：

```text
Take(T::New()) 接管已有引用，不额外 Register
拷贝 smart pointer 会 Register
析构 smart pointer 会 UnRegister
赋值给空 smart pointer 会释放旧引用
```

示例：

```text
vtkSmartPointer<vtkObject> object =
  vtkSmartPointer<vtkObject>::Take(vtkObject::New());
```

### `vtkNew`

新增 `vtkNew.h`。

本阶段支持：

```text
构造时 T::New()
析构时 Delete()
GetPointer()
operator->
operator T*
```

示例：

```text
vtkNew<vtkSphereSource> sphere;
sphere->SetRadius(2.0);
```

`vtkNew` 不支持拷贝，表示“这个变量独占持有一个 VTK 对象引用”。

## `vtkSmartPointer` 和 `vtkNew` 的区别

`vtkSmartPointer` 更适合共享对象：

```text
可以拷贝
会 Register / UnRegister
适合多个对象共同持有
```

`vtkNew` 更适合局部变量：

```text
不能拷贝
离开作用域自动 Delete
适合函数内部临时创建对象
```

## 这样设计的好处

- 减少手写 `Delete()`。
- 引用计数变化更可控。
- pipeline 示例可以用更接近现代 VTK 的写法。
- 为后续更复杂对象关系做准备。
- 仍然保持源码短，便于理解引用计数和智能指针配合方式。

## 做了哪些简化

Stage 12 暂时不实现：

```text
跨类型智能指针转换
移动语义
TakeReference / NewInstance 等完整 VTK API
weak pointer
线程安全引用计数
和 STL 智能指针的完整兼容
复杂模板重载
```

当前只实现本阶段测试和教学需要的最小行为。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage12.cpp
```

它验证：

```text
Take() 不增加额外引用
拷贝会 Register
拷贝析构会 UnRegister
赋值空指针会释放旧对象
vtkNew 能在 pipeline 中使用
```

再看：

```text
MiniVTK/vtkSmartPointer.h
MiniVTK/vtkNew.h
MiniVTK/vtkObjectBase.h
```

最重要的关系是：

```text
vtkObjectBase::Register()
vtkObjectBase::UnRegister()
  <- vtkSmartPointer 自动调用
  <- vtkNew 析构时调用 Delete()
```

