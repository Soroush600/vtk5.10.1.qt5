# Stage 182 设计说明：Class Hierarchy Dumper

## 目标

Stage 182 加入一个类继承关系输出器：

```text
vtkClassHierarchyDumper
```

它可以手工登记类名和父类名，并输出继承深度、父类查询、缩进树和边列表。

## 为什么这样设计

阅读 VTK 源码时，一个常见困难是类很多，但继承关系不直观。例如：

```text
vtkObjectBase -> vtkObject -> vtkProp -> vtkActor
```

如果先能把 MiniVTK 的继承关系转成一棵小树，再去看真实 VTK 的类层次，就更容易理解哪些能力来自基类，哪些能力属于具体子类。

本阶段不做 C++ 解析器，只提供一个可手工填充的教学版 dumper。

## 新增类

新增：

```text
vtkClassHierarchyDumper
```

核心接口：

```text
AddClass(className, superclassName)
GetNumberOfClasses()
GetClassName(index)
GetSuperclassName(className)
GetDepth(className)
BuildTree()
BuildSummary()
```

## 方法

内部保存一个线性 class node 列表：

```text
Name
Superclass
```

`GetDepth()` 从当前类沿父类链向上查找，根类深度为 0。

`BuildTree()` 从没有父类的根节点开始递归输出缩进树：

```text
vtkObjectBase
  vtkObject
    vtkProp
      vtkActor
```

`BuildSummary()` 输出类到父类的边：

```text
vtkActor -> vtkProp
```

## 这样做的好处

- 用很少代码表达继承关系的核心结构。
- 为后续源码阅读工具提供基础数据结构。
- 不依赖编译器 AST 或外部脚本，保持 stage 可独立编译。
- 测试可以直接验证父类查询、继承深度和树形输出。

## 测试覆盖

测试验证：

- 新 dumper 初始为空。
- 能登记多个类节点。
- 能按登记顺序读取类名。
- 能根据类名查询父类。
- 能计算 `vtkActor` 的继承深度。
- `BuildTree()` 输出缩进树。
- `BuildSummary()` 输出类继承边。

## 和前面阶段的关系

Stage 181：

```text
vtkModuleLayoutNotes -> 模块和源码目录地图
```

Stage 182：

```text
vtkClassHierarchyDumper -> 类继承关系地图
```

后续 stage 可以继续把对象注册表、存活对象报告和源码映射表接到这些阅读工具上。

## 本阶段边界

本阶段刻意不做：

- 不扫描头文件。
- 不解析 C++ 语法。
- 不处理多继承。
- 不自动发现 `IsA()` 关系。
- 不输出 DOT 图。

这些内容可以在后续源码阅读工具阶段逐步扩展。
