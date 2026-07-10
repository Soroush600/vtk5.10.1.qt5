# Stage 135 设计说明：Field Data

## 目标

Stage 135 加入轻量 `vtkFieldData`，并让 `vtkDataObject` 暴露自己的 field data。

本阶段的核心结构是：

```text
vtkDataObject
  vtkFieldData FieldData
```

`vtkFieldData` 用来保存不直接绑定到 point 或 cell 的属性数组，例如时间、数据来源、整体统计值、辅助范围等。

## 为什么这样设计

VTK 中常见的属性数据可以粗略分为三类：

```text
point data：每个点一个或多个属性值
cell data：每个单元一个或多个属性值
field data：不绑定具体几何元素的普通字段数组
```

Stage 134 已经把 `vtkDataSetAttributes` 整理成统一数组集合。Stage 135 直接让 `vtkFieldData` 继承这个集合能力：

```text
vtkFieldData : vtkDataSetAttributes
```

这样可以复用已有的：

- `AddArray()`
- `GetArray(name)`
- `GetArray(index)`
- `GetArrayIndex(name)`
- `RemoveArray(name)`
- `ShallowCopy()`

## 放在 vtkDataObject 上

`vtkFieldData` 属于数据对象，而不是只属于几何数据集。

因此本阶段把它放在 `vtkDataObject` 内部：

```text
class vtkDataObject
{
  vtkFieldData FieldData;
};
```

这样 `vtkPolyData`、`vtkImageData`、`vtkStructuredGrid` 等后续所有数据对象都可以自然继承 field data 能力。

## 为什么不是指针

本项目当前还没有完整对象工厂和引用计数所有权系统。为了保持源码可读，本阶段使用内置成员：

```text
vtkFieldData FieldData;
```

好处是：

1. `GetFieldData()` 永远返回有效指针。
2. 不需要解释空指针初始化和析构所有权。
3. 学习重点保持在 VTK 数据模型，而不是内存管理细节。

真实 VTK 会有更完整的对象生命周期管理，这部分后续在对象系统阶段再展开。

## 与 point data / cell data 的区别

`vtkPointData` 和 `vtkCellData` 表示与几何拓扑对齐的属性：

```text
point data array tuple count ~= number of points
cell data array tuple count ~= number of cells
```

`vtkFieldData` 不做这种绑定：

```text
field data array tuple count 可以是任意数量
```

例如一个数据对象可以有 1000 个点，但 field data 中只保存两个时间值或一个整体 bounds hint。

## 本阶段边界

本阶段刻意不做：

- 不检查 field data 数组 tuple 数是否和点或 cell 对齐。
- 不新增 int、double、unsigned char 等数组类型。
- 不实现 field data 的深层所有权管理。
- 不加入 attribute role 之外的新语义。

这些内容会放到后续 stage，避免一次引入过多概念。
