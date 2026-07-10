# Stage 54 设计说明：Elevation Filter

## 目标

Stage 54 新增：

```text
vtkElevationFilter
```

它根据点在一条方向线上的投影生成 0..1 的点标量数组。

## 为什么需要这个阶段

前面已经有 scalar color mapping 和 lookup table，但还缺少“由 filter 生成标量”的例子。`vtkElevationFilter` 是 VTK 中很直观的数据处理器：用空间位置生成颜色标量。

## 主要设计

新增文件：

```text
MiniVTK/vtkElevationFilter.h
```

核心接口：

```text
SetInputData()
SetLowPoint()
SetHighPoint()
Update()
GetOutput()
```

计算方法：

```text
axis = HighPoint - LowPoint
t = dot(point - LowPoint, axis) / dot(axis, axis)
t clamp 到 0..1
```

输出会复制输入点和三角形，并在 point data 上设置名为 `Elevation` 的 `vtkFloatArray`。

## 这样设计的好处

- 展示 filter 如何生成 point scalar。
- 把几何位置和颜色映射管线连接起来。
- 为 contour filter 准备标量数据输入。
- 实现简单，数学关系清楚。

## 做了哪些简化

Stage 54 暂时不实现：

```text
输入连接 SetInputConnection()
复制 quad
复制已有 point data/cell data
自定义 scalar range
非 clamp 模式
```

当前只实现：

```text
复制点和三角形
按 low/high point 生成 0..1 标量
把标量设置为 output point scalars
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage54.cpp
```

再看源码：

```text
MiniVTK/vtkElevationFilter.h
MiniVTK/vtkFloatArray.h
MiniVTK/vtkPointData.h
```

这一阶段的重点是理解 VTK filter 不只改变几何，也可以生成属性数据。
