# Stage 139 设计说明：DataSet Copy Summary

## 目标

Stage 139 总结数据集复制语义，加入教学类 `vtkDataSetCopySummary`。

本阶段重点不是新增复杂拷贝机制，而是把前面已经出现的三种复制方式明确区分出来：

```text
CopyStructure
ShallowCopy
DeepCopy
```

## 为什么需要单独总结

VTK 的数据对象通常同时包含几类内容：

```text
几何点
拓扑 cell
point data
cell data
field data
缓存状态
```

不同复制方式并不是“复制多一点或少一点”这么简单，而是有明确语义：

```text
CopyStructure：只复制结构
ShallowCopy：复制结构，共享属性数组
DeepCopy：复制结构，复制属性数组内容
```

如果不把这些语义分清，后续写 filter、pipeline、reader/writer 时很容易混淆数据所有权。

## vtkDataSetCopySummary

`vtkDataSetCopySummary` 是一个代码化文档类。

它提供：

```text
GetNumberOfEntries()
GetEntryName(index)
CopiesGeometry(name)
CopiesTopology(name)
CopiesAttributes(name)
OwnsAttributeCopies(name)
BuildText()
```

内部用一个小表格描述三种复制模式：

```text
CopyStructure：geometry=true, topology=true, attributes=false, owns=false
ShallowCopy：geometry=true, topology=true, attributes=true, owns=false
DeepCopy：geometry=true, topology=true, attributes=true, owns=true
```

## 与 vtkPolyData 的关系

`vtkPolyData` 已经有对应方法：

```text
CopyStructure(input)
ShallowCopy(input)
DeepCopy(input)
```

本阶段测试会验证：

- `CopyStructure` 会复制 points 和 cells，但不会复制 point scalars。
- `ShallowCopy` 会共享源数据的属性数组指针。
- `DeepCopy` 会创建新的属性数组对象，并保留原数组值。

这样文档说明和真实代码行为能互相印证。

## 三种复制方式的意义

### CopyStructure

适合 filter 想保留输入几何结构，但重新计算属性数据的场景。

```text
输出 points/cells 来自输入
输出 scalars/normals 等属性重新生成
```

### ShallowCopy

适合快速传递数据对象，或者多个对象共享同一份属性数组的场景。

```text
复制对象外壳
共享数组指针
不拥有数组副本
```

这很快，但修改共享数组时会影响所有共享者。

### DeepCopy

适合需要完全独立数据副本的场景。

```text
复制结构
复制属性数组内容
新对象拥有自己的数组
```

它更安全，但成本更高。

## 本阶段边界

本阶段刻意不做：

- 不重新设计 `vtkPolyData` 的复制实现。
- 不给所有数据集都补齐三种复制方法。
- 不处理 field data 的完整复制策略。
- 不实现 copy-on-write。
- 不实现引用计数数组所有权。

当前目标是把复制语义讲清楚，为后续 filter 输出和 pipeline 数据传递做准备。
