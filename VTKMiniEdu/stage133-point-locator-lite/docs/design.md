# Stage 133 设计说明：Point Locator Lite

## 目标

Stage 133 加入轻量 `vtkPointLocator`，支持最近点查找。

当前实现只支持 `vtkUnstructuredGrid`，并只做最小版本：

```text
输入 unstructured grid
缓存所有点坐标
按查询点线性扫描最近点
返回最近 point id
保存最近距离平方
```

## 为什么这样设计

真实 VTK 的 point locator 通常会建立空间索引，用来加速最近点、半径内点集、邻域点等查询。

Stage 133 先不进入 kd-tree、bucket、octree 等结构，而是提炼最核心的接口和数据流：

```text
DataSet points -> locator cache -> nearest point query
```

这样后续再加入空间划分时，接口已经稳定，内部实现可以替换。

## 主要接口

```text
vtkPointLocator::SetDataSet(grid)
vtkPointLocator::GetDataSet()
vtkPointLocator::BuildLocator()
vtkPointLocator::GetNumberOfPoints()
vtkPointLocator::GetPoint(pointId)
vtkPointLocator::FindClosestPoint(x, y, z)
vtkPointLocator::GetClosestPointDistance2()
```

## 构建 locator

`BuildLocator()` 会把输入网格的点复制到内部缓存：

```text
for each point id:
  Points.push_back(grid.GetPoint(pointId))
```

当前阶段不建立树，也不做桶划分。

## 最近点查找

`FindClosestPoint(x, y, z)` 会线性扫描缓存点：

```text
bestPointId = 0
bestDistance2 = distance2(query, Points[0])

for each point:
  if distance2(query, point) < bestDistance2:
    update best
```

查询成功后，`GetClosestPointDistance2()` 返回最近点距离平方。

使用距离平方可以避免不必要的 `sqrt()`，这是最近点查找里常见的小优化。

## 和前一阶段的关系

Stage 132：

```text
vtkCellLocator
按 cell bounds 查找候选 cell
```

Stage 133：

```text
vtkPointLocator
按点坐标查找最近 point
```

两者都是空间查询工具，但查询对象不同：

```text
cell locator   面向 cell
point locator  面向 point
```

## 目前没有做什么

```text
不做 kd-tree
不做 bucket locator
不支持半径查询
不支持返回多个最近点
不支持动态插点
不支持 PolyData / StructuredGrid 输入
不支持并行构建
```

这些内容可以继续拆到后续 stage。

## 测试方法

测试覆盖：

```text
无输入时 BuildLocator() 失败
输入 unstructured grid 后可以构建 locator
缓存点数量等于输入点数量
查询靠近不同轴向点的位置能返回对应 point id
保存最近距离平方
可以读取 cached point 坐标
清空输入会清空 cached points
空 locator 查询返回 -1
```

## 学习价值

这一阶段的重点是理解 locator 的接口与实现可以分离：

```text
外部使用 FindClosestPoint()
内部可以先线性扫描
后续再替换为空间索引
```

这也是阅读真实 VTK locator 源码时的关键：先看对外语义，再看内部加速结构。
