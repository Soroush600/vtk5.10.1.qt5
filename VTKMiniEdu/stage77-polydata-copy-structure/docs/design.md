# Stage 77 设计说明：PolyData Copy Structure

## 目标

Stage 77 给 `vtkPolyData` 加入 `CopyStructure()`，用于复制数据集的几何结构：

```text
points
triangles / quads / lines / polylines / polygons / vertices
global cell type order
```

它故意不复制 point data、cell data 和 point normals。

## 为什么需要这个阶段

VTK 里经常需要“保留拓扑结构，但重新计算属性数据”。例如：

```text
filter 复用输入的点和 cell 结构，然后生成新的 scalars
算法输出和输入拥有相同拓扑，但属性数组不同
调试数据结构时只关心几何连接关系
```

如果每次都手动复制点、三角形、线段、多边形，调用者会把数据结构细节散落到很多地方。`CopyStructure()` 把这个动作集中到 `vtkPolyData` 内部。

## 主要设计

`vtkPolyData::CopyStructure(const vtkPolyData* input)` 做三件事：

```text
1. 清空当前对象已有的 points 和 cell 拓扑。
2. 如果 input 为空，保持空结构并更新时间戳。
3. 如果 input 有效，复制 points、各类 cell 容器和 CellTypes。
```

不复制的内容包括：

```text
PointData
CellData
PointNormals
```

## 这样设计的好处

- 明确区分“几何结构”和“属性数据”。
- 让后续 `ShallowCopy()` / `DeepCopy()` 有更清晰的对照。
- filter 可以复用结构复制逻辑，减少重复代码。
- 测试可以直接验证拓扑复制和属性不复制这两个边界。

## 做了哪些简化

Stage 77 暂时不实现：

```text
vtkDataObject
vtkDataSet
ShallowCopy
DeepCopy
属性数组引用计数共享
```

当前只实现最小结构复制：

```text
复制几何点
复制 cell 拓扑
复制 cell type 顺序
不复制属性数据
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage77.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解：结构复制不是完整数据复制。它保留“这个数据集长什么样”，但不带走“这个数据集上挂了什么属性”。
