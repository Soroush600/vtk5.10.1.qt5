# Stage 134 设计说明：Dataset Attributes

## 目标

Stage 134 强化 `vtkDataSetAttributes`，让 point data、cell data 这类属性集合拥有统一的数组管理入口。

本阶段不引入新的数据类型，也不进入 `vtkFieldData`。重点是把已有的 `vtkDataArray` 容器整理成更像 VTK 的使用方式：

```text
AddArray / SetScalars / SetNormals / SetTCoords
GetArray(name) / GetArray(index)
GetArrayName(index) / GetArrayIndex(name)
HasArray(name)
RemoveArray(name)
CopyAttributeRolesFrom(input)
```

## 为什么这样设计

真实 VTK 里，几何数据和属性数据是分开的：

```text
vtkDataSet
  geometry/topology
  point data
  cell data
  field data
```

前面阶段已经有 `vtkPointData` 和 `vtkCellData`，它们都继承自 `vtkDataSetAttributes`。Stage 134 的目的不是增加复杂算法，而是让这个共同基类真正承担“属性数组集合”的职责。

这样设计有三个好处：

1. `vtkPointData` 和 `vtkCellData` 可以复用同一套数组管理逻辑。
2. active scalars、normals、tcoords 只是数组集合中的角色，不需要单独维护另一套存储结构。
3. 后续加入 `vtkFieldData`、更多 `vtkDataArray` 子类、mapper 属性绑定时，都可以使用统一入口。

## 数组集合

内部仍然使用最简单的结构：

```text
std::vector<vtkDataArray*> Arrays
```

按名字查找、按名字删除、按索引访问都通过线性扫描完成。

这是有意保留的简化：当前项目是源码学习版，优先让数据结构透明，而不是提前引入 map、引用计数或复杂所有权。

## Active Attribute 角色

`Scalars`、`Normals`、`TCoords` 不复制数组数据，只保存指针：

```text
vtkDataArray* Scalars
vtkDataArray* Normals
vtkDataArray* TCoords
```

调用 `SetScalars(array)` 时，会同时把数组加入 `Arrays`。因此 active attribute 既是一个角色，也是数组集合中的成员。

删除数组时，如果被删除的数组正好是 active role，会同步清空对应角色：

```text
RemoveArray("normals")
  remove array from Arrays
  if Normals == removed array:
    Normals = 0
```

这能避免 `GetNormals()` 返回已经不在集合里的数组。

## 角色复制

`CopyAttributeRolesFrom(input)` 是浅复制角色关系：

```text
SetScalars(input.GetScalars())
SetNormals(input.GetNormals())
SetTCoords(input.GetTCoords())
```

它不会复制数组内容，也不接管数组生命周期。

这个方法用于表达 VTK 中常见的“输出继承输入属性角色”的概念。真正的数据深拷贝仍然由已有的 `DeepCopy()` 负责。

## 和前一阶段的关系

Stage 133：

```text
vtkPointLocator
从数据集中取点，建立最近点查询缓存
```

Stage 134：

```text
vtkDataSetAttributes
统一管理点属性、单元属性中的数组和 active role
```

两者都服务于后续更完整的数据集模型：locator 依赖几何点，mapper 和 filter 后续会依赖属性数组。

## 本阶段边界

本阶段刻意不做：

- 不加入 `vtkFieldData`。
- 不加入 int、double、unsigned char 等新数组类型。
- 不实现引用计数所有权。
- 不实现高性能名字索引。

这些内容分别留给后续 stage，使每一节只解释一个核心概念。
