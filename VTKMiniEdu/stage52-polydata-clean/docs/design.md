# Stage 52 设计说明：PolyData Clean

## 目标

Stage 52 新增一个最小清理 filter：

```text
vtkCleanPolyData
```

它把输入 `vtkPolyData` 中坐标完全相同的重复点合并，并重映射三角形索引。

## 为什么需要这个阶段

从 Stage 31 开始，MiniVTK 已经有了数据数组、point data、cell data 和 reader/writer。后续如果继续学习 VTK 的 filter，需要先有一个典型的数据处理对象。

`vtkCleanPolyData` 是很适合教学的第一个 filter，因为它展示了几个核心动作：

```text
遍历输入点
建立旧点 id 到新点 id 的映射
生成新的输出点表
重建 cell 索引
接入 vtkPolyDataAlgorithm 的 Update() 缓存机制
```

## 主要设计

### `vtkCleanPolyData`

新增文件：

```text
MiniVTK/vtkCleanPolyData.h
```

继承：

```text
vtkPolyDataAlgorithm
```

核心接口：

```text
SetInputData(vtkPolyData*)
GetInput()
Update()
GetOutput()
```

### 点合并方法

当前使用精确坐标作为 key：

```text
std::tuple<double, double, double>
```

处理流程：

```text
for each input point:
  如果坐标没出现过，添加到 output
  如果坐标已出现，复用已有 output point id
  记录 remap[oldId] = newId

for each input triangle:
  使用 remap 重建三角形点 id
```

## 这样设计的好处

- 展示 filter 如何生成新的 polydata，而不是原地修改输入。
- 显式保留 old id 到 new id 的映射思路，便于理解 VTK 数据处理管线。
- 复用 `vtkPolyDataAlgorithm` 的 `Update()` 和 MTime 缓存模型。
- 实现很小，适合作为后续 triangle filter、clip filter、contour filter 的起点。

## 做了哪些简化

Stage 52 暂时不实现：

```text
tolerance
相对 tolerance
退化三角形删除
point data/cell data 复制
locator 空间索引
输入连接 SetInputConnection()
```

当前只实现：

```text
精确坐标重复点合并
三角形索引重映射
输入 MTime 参与缓存判断
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage52.cpp
```

它验证：

```text
重复点被合并
三角形数量保持
重复点引用被重映射到同一个 output point id
```

再看源码：

```text
MiniVTK/vtkCleanPolyData.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解 VTK filter 的基本模式：输入数据不直接显示，而是经过算法对象生成新的输出数据。
