# Stage 184 设计说明：Live Object Report

## 目标

Stage 184 加入一个存活对象报告器：

```text
vtkLiveObjectReport
```

它读取 `vtkObjectRegistry` 中的当前对象记录，输出对象总数、按类统计和对象残留警告。

## 为什么这样设计

Stage 183 已经有运行时对象注册表，但注册表只是保存数据。阅读对象生命周期时，还需要一个面向调试输出的报告层：

```text
Registry -> LiveObjectReport -> 可读文本
```

这样可以把“收集对象”和“解释对象状态”分开，后续如果要接入 logger、控制台命令或测试报告，也不会污染注册表本身。

## 新增类

新增：

```text
vtkLiveObjectReport
```

核心接口：

```text
SetRegistry(registry)
GetRegistry()
GetLiveObjectCount()
HasLiveObjects()
BuildReport()
```

## 方法

`vtkLiveObjectReport` 只保存一个非拥有指针：

```text
vtkObjectRegistry* Registry
```

`BuildReport()` 输出：

```text
Live objects: 2
vtkObjectBase: 1
vtkObject: 1
WARNING: live objects remain
```

如果注册表为空，则输出：

```text
Live objects: 0
No live objects.
```

## 这样做的好处

- 把对象收集和报告格式分离。
- 不拥有对象，不改变引用计数行为。
- 为后续控制台命令、测试泄漏检查和对象模型阅读指南做准备。
- 测试可以直接验证报告内容和告警状态。

## 测试覆盖

测试验证：

- 能保存并返回注册表指针。
- 能统计当前存活对象数量。
- 注册表非空时 `HasLiveObjects()` 为真。
- report 包含总数 `Live objects: 2`。
- report 包含按类统计，例如 `vtkObject: 1`。
- report 在对象残留时包含 `WARNING`。
- 注册表清空后 `HasLiveObjects()` 变为假。

## 和前面阶段的关系

Stage 183：

```text
vtkObjectRegistry -> 保存当前登记对象
```

Stage 184：

```text
vtkLiveObjectReport -> 把登记对象转成可读诊断报告
```

后续 stage 可以继续把 GPU 资源、pipeline 连接和场景结构也做成类似的 report/inspector。

## 本阶段边界

本阶段刻意不做：

- 不自动注册对象。
- 不自动在程序退出时检查泄漏。
- 不保存对象创建堆栈。
- 不读取真实引用计数。
- 不处理线程安全。

这些内容可以在更完整的调试工具阶段继续扩展。
