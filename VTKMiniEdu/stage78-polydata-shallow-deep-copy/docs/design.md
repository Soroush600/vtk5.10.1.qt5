# Stage 78 设计说明：PolyData Shallow Deep Copy

## 目标

Stage 78 在 `vtkPolyData` 上加入两种复制语义：

```text
ShallowCopy：复制结构，共享属性数组指针
DeepCopy：复制结构，克隆属性数组内容
```

这一步建立 VTK 里非常重要的“浅拷贝”和“深拷贝”区别。

## 为什么需要这个阶段

Stage 77 的 `CopyStructure()` 只复制几何结构，不复制属性数据。真实使用中还需要两种更完整的复制：

```text
浅拷贝：快速复制对象外壳，多个数据集共享同一批数组。
深拷贝：复制出完全独立的数据，后续修改原数组不会影响副本。
```

这也是学习 VTK 数据对象生命周期和内存所有权的入口。

## 主要设计

`vtkPolyData::ShallowCopy()`：

```text
1. 清理自己之前深拷贝拥有的数组。
2. 调用 CopyStructure() 复制 points 和 cell 拓扑。
3. 让 PointData / CellData 共享输入对象的数组指针。
```

`vtkPolyData::DeepCopy()`：

```text
1. 清理自己之前深拷贝拥有的数组。
2. 调用 CopyStructure() 复制 points 和 cell 拓扑。
3. 通过 vtkDataArray::NewDeepCopy() 克隆属性数组。
4. 把克隆出的数组放入 OwnedAttributeArrays，由 vtkPolyData 析构时释放。
```

`vtkFloatArray` 实现最小 `NewDeepCopy()`，复制名称、分量数和值数组。

## 这样设计的好处

- 复用 Stage 77 的结构复制逻辑，避免在浅/深拷贝里重复拓扑代码。
- 浅拷贝保留 VTK 常见的指针共享语义，适合快速传递数据。
- 深拷贝让副本拥有独立数组，适合需要隔离修改的场景。
- `vtkDataSetAttributes` 负责属性数组复制，`vtkPolyData` 负责数组生命周期，职责边界更清楚。

## 做了哪些简化

Stage 78 暂时不实现：

```text
完整引用计数数组
所有 vtkDataArray 子类
field data
copy flags
ghost arrays
```

当前只覆盖教学版已经使用的：

```text
vtkFloatArray
PointData scalars
CellData scalars
浅拷贝共享指针
深拷贝克隆内容
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage78.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkDataSetAttributes.h
MiniVTK/vtkDataArray.h
MiniVTK/vtkFloatArray.h
```

这一阶段的重点是理解：`CopyStructure()`、`ShallowCopy()` 和 `DeepCopy()` 是三个不同层级的复制，不应该混在一起。
