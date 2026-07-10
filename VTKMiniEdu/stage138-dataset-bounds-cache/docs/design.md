# Stage 138 设计说明：DataSet Bounds Cache

## 目标

Stage 138 为数据集加入教学版 bounds 缓存和失效策略。

本阶段覆盖两个已有数据集：

```text
vtkPolyData
vtkUnstructuredGrid
```

之前每次调用 `GetBounds()` 都会扫描所有点。现在改为：

```text
第一次 GetBounds()：扫描点并缓存 bounds
第二次 GetBounds()：直接返回缓存
数据修改 Modified()：标记缓存失效
下一次 GetBounds()：重新扫描并更新缓存
```

## 为什么需要 bounds cache

`bounds` 是渲染和交互中非常常用的信息。

例如：

- `ResetCamera()` 需要场景 bounds。
- picker 可以先用 bounds 做粗略判断。
- mapper 可以用 bounds 做裁剪或可见性判断。
- locator 和过滤器也经常需要空间范围。

如果每次查询都重新扫描所有点，点数一多就会浪费大量时间。

因此 VTK 常见做法是：

```text
计算一次
缓存结果
数据变化时失效
需要时再重算
```

## 当前缓存字段

本阶段在数据集类中加入：

```text
mutable vtkBoundingBox BoundsCache
mutable bool BoundsCacheValid
mutable unsigned long BoundsBuildTime
mutable int BoundsComputeCount
```

其中：

- `BoundsCache` 保存缓存的包围盒。
- `BoundsCacheValid` 表示缓存是否可用。
- `BoundsBuildTime` 记录最近一次 bounds 计算时间。
- `BoundsComputeCount` 是教学观察接口，用来证明缓存是否复用。

## 为什么使用 mutable

`GetBounds()` 从调用者角度看是查询操作，所以接口保持：

```text
vtkBoundingBox GetBounds() const
```

但是第一次查询时内部需要更新缓存。

这类“逻辑上 const，物理上会更新缓存”的场景适合使用 `mutable`。

这样调用方仍然可以把 `GetBounds()` 当作只读查询，而类内部可以维护缓存。

## 失效策略

数据修改时调用 `Modified()`：

```text
Modified()
  MTime = NextTime()
  BoundsCacheValid = false
```

注意：`Modified()` 不立刻重算 bounds。

它只标记缓存失效。真正的计算推迟到下一次 `GetBounds()`：

```text
GetBounds()
  if cache valid:
    return cache

  scan points
  update cache
  mark cache valid
```

这种方式叫延迟计算，可以避免数据连续修改时反复重算。

## 教学观察接口

本阶段加入两个观察接口：

```text
GetBoundsBuildTime()
GetBoundsComputeCount()
```

它们不是完整 VTK API，只是教学辅助：

- 第一次查询后 `ComputeCount` 变为 1。
- 第二次查询不变，说明用了缓存。
- 添加点后 `ComputeCount` 仍不变，说明只是失效。
- 下一次查询后 `ComputeCount` 变为 2，说明重新计算。

## 本阶段边界

本阶段刻意不做：

- 不把缓存上移到 `vtkDataSet` 基类。
- 不处理所有数据集类型。
- 不实现多线程缓存保护。
- 不区分几何修改和属性修改。
- 不实现真实 VTK 的完整 `ComputeBounds()` 层次。

当前目标是看清楚 bounds 缓存和 `Modified()` 失效之间的关系。
