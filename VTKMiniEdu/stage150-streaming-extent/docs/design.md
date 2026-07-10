# Stage 150 设计说明：Streaming Extent

## 目标

Stage 150 加入最小 streaming extent 概念：

```text
vtkStreamingExtentSource
```

它有一个完整数据范围：

```text
WholeExtent
```

也可以接收一次局部更新请求：

```text
UpdateExtent
```

执行时，如果存在 update extent，就只生成这个局部范围的数据；否则生成 whole extent。

## 为什么这样设计

真实 VTK 的 streaming demand-driven pipeline 可以让下游只请求大数据集的一部分。例如图像数据很大时，不一定每次都生成完整体数据。

本阶段不实现完整 VTK streaming 机制，只保留最核心概念：

```text
完整数据范围 != 本次请求范围
```

这能让学习者先理解：

- `WholeExtent` 表示数据理论上有多大。
- `UpdateExtent` 表示本次 update 需要哪一块。
- source 可以根据 update extent 只生成局部数据。

## 新增类

新增：

```text
vtkStreamingExtentSource
```

它继承自：

```text
vtkPolyDataAlgorithm
```

本阶段用 `vtkPolyData` 表达 extent 中的格点。每个整数坐标生成一个 point。

例如：

```text
UpdateExtent = {2, 4, 3, 5, 0, 0}
```

会生成：

```text
x: 2, 3, 4
y: 3, 4, 5
z: 0
```

共：

```text
3 * 3 * 1 = 9
```

个点。

## 和 Executive Request 的关系

Stage 143 已经让 executive 在 `REQUEST_UPDATE_EXTENT` 阶段记录 update extent。

Stage 150 让 source 在 `RequestData()` 中实际使用 update extent。

这两个阶段合起来说明：

```text
REQUEST_UPDATE_EXTENT 负责表达需求
REQUEST_DATA 负责按需求生成数据
```

## 测试覆盖

本阶段测试验证：

- source 能保存 whole extent。
- source 能接收 update extent。
- update 后能记录最近生成的 extent。
- 请求局部 extent 时，只生成局部点数。
- 清除 update extent 后，会退回生成 whole extent。

## 本阶段边界

本阶段刻意不做：

- 不实现 `vtkImageData` 的真实 extent 生成。
- 不做多级 pipeline 的 extent 反向传播。
- 不裁剪越界 update extent。
- 不处理 piece、ghost level 或时间步。
- 不生成 cell，只生成点。

这些内容留给后续 streaming 和 image pipeline 阶段。
