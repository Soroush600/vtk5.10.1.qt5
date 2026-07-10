# Stage 151 设计说明：Image Streaming

## 目标

Stage 151 加入：

```text
vtkStreamingImageSource
```

它使用 `WholeExtent` 和 `UpdateExtent` 生成一个局部 `vtkImageData` 块。

Stage 150 用 `vtkPolyData` 的点来模拟 extent。Stage 151 则把这个概念落到 `vtkImageData` 上。

## 为什么这样设计

图像数据天然适合 streaming：

```text
完整图像可能很大
下游通常只需要其中一个 extent
source 可以只生成这一块
```

真实 VTK 中 image source 会参与 `vtkStreamingDemandDrivenPipeline`。MiniVTK 当前的主 pipeline 仍以 `vtkPolyDataAlgorithm` 为核心，所以本阶段先用一个独立的 image source 表达概念，避免为了一个教学点过早改造整套算法基类。

## 新增类

新增：

```text
vtkStreamingImageSource
```

它继承自：

```text
vtkObject
```

并持有：

```text
vtkImageData Output
```

核心接口：

```text
SetWholeExtent(extent)
SetUpdateExtent(extent)
ClearUpdateExtent()
Update()
GetOutput()
GetLastGeneratedExtent(extent)
```

## Extent 到 Dimensions 的映射

`vtkImageData` 当前使用 dimensions 表示本地数据块大小。

如果请求：

```text
UpdateExtent = {4, 6, 1, 2, 1, 1}
```

那么局部 image dimensions 是：

```text
xDim = 6 - 4 + 1 = 3
yDim = 2 - 1 + 1 = 2
zDim = 1 - 1 + 1 = 1
```

因此 scalar 数量为：

```text
3 * 2 * 1 = 6
```

## Scalar 填充值

为了让测试能确认局部块来自全局坐标，本阶段把 scalar 设置为：

```text
globalX * 100 + globalY * 10 + globalZ
```

例如局部块原点对应全局坐标：

```text
x=4, y=1, z=1
```

scalar 为：

```text
411
```

这不是真实图像算法，只是教学用的可观察编码。

## 和 Stage 150 的关系

Stage 150 说明：

```text
update extent 可以让 source 只生成局部数据
```

Stage 151 说明：

```text
对 ImageData 来说，局部 extent 会变成本地 dimensions 和 scalar buffer
```

这为后续 image mapper、slice mapper 和 streaming pipeline 打基础。

## 测试覆盖

本阶段测试验证：

- image source 能记录最近生成的 extent。
- image source 会使用 requested update extent。
- 输出 image dimensions 等于 requested extent 的尺寸。
- scalar 数量等于局部块点数。
- scalar 值能反映全局 ijk 坐标。

## 本阶段边界

本阶段刻意不做：

- 不把 image source 接入 `vtkExecutive`。
- 不引入 `vtkImageAlgorithm` 基类。
- 不处理 origin、spacing 和全局坐标偏移。
- 不裁剪越界 extent。
- 不处理多 piece、ghost level 或时间步。

这些内容留给后续 image pipeline 和 streaming 深化阶段。
