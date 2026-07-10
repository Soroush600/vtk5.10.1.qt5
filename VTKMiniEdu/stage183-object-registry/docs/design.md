# Stage 183 设计说明：Object Registry

## 目标

Stage 183 加入一个运行时对象注册表：

```text
vtkObjectRegistry
```

它可以登记对象指针和类名，按类统计对象数量，并输出当前注册对象摘要。

## 为什么这样设计

真实 VTK 的对象生命周期和引用计数关系比较复杂。阅读源码时，经常需要知道：

```text
哪些对象还活着？
它们分别是什么类型？
某一类对象当前有多少个？
```

本阶段先做一个外部注册表，不修改 `vtkObjectBase` 的生命周期逻辑。这样可以保持实现简单，同时为后续 live object report 和引用计数调试做准备。

## 新增类

新增：

```text
vtkObjectRegistry
```

核心接口：

```text
RegisterObject(object, className)
UnRegisterObject(object)
Contains(object)
GetNumberOfObjects()
GetNumberOfObjects(className)
GetClassName(index)
BuildSummary()
```

## 方法

内部保存一个对象记录列表：

```text
Object
ClassName
```

`RegisterObject()` 会忽略空指针和重复指针。

`UnRegisterObject()` 按指针删除记录。

`BuildSummary()` 按类名输出数量，例如：

```text
vtkObjectBase: 1
vtkActor: 1
```

## 这样做的好处

- 不侵入已有对象模型，风险小。
- 让运行时对象观察能力先独立成型。
- 为后续存活对象报告提供数据来源。
- 测试可以直接验证注册、注销、包含查询和按类统计。

## 测试覆盖

测试验证：

- 新注册表初始为空。
- 能注册 `vtkObjectBase`、`vtkObject` 和 `vtkActor`。
- 能统计对象总数。
- 能按类名统计对象数量。
- 能按插入顺序读取类名。
- 能查询某个指针是否已注册。
- summary 包含类名和数量。
- 注销后对象数量减少，且指针不再存在。

## 和前面阶段的关系

Stage 182：

```text
vtkClassHierarchyDumper -> 类继承关系
```

Stage 183：

```text
vtkObjectRegistry -> 运行时对象集合
```

后续 stage 可以用对象注册表输出存活对象报告，并结合引用计数 trace 观察对象生命周期。

## 本阶段边界

本阶段刻意不做：

- 不自动挂接 `vtkObjectBase::New()`。
- 不自动拦截 `UnRegister()`。
- 不保存引用计数。
- 不处理线程安全。
- 不拥有对象生命周期。

这些内容可以在后续 live object report 和 object model 阅读阶段继续扩展。
