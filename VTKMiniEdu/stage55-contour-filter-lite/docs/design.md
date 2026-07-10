# Stage 55 设计说明：Contour Filter Lite

## 目标

Stage 55 新增轻量等值线 filter：

```text
vtkContourFilter
```

它读取点标量，在三角形边上插值，输出 contour 线段。

## 为什么需要这个阶段

Stage 54 已经能生成点标量。等值线/等值面是 VTK 数据可视化中非常核心的 filter。教学版先实现二维意义上的三角形等值线：

```text
标量场 + 等值 -> 线段
```

## 主要设计

### `vtkPolyData` 增加 line

新增接口：

```text
AddLine(a, b)
GetNumberOfLines()
GetLine(index)
```

### `vtkContourFilter`

新增文件：

```text
MiniVTK/vtkContourFilter.h
```

处理流程：

```text
读取 input point scalars
遍历每个 triangle 的三条边
如果等值穿过边，则线性插值生成一个输出点
一个 triangle 生成两个交点时，添加一条 line
```

插值公式：

```text
t = (value - s0) / (s1 - s0)
p = p0 + (p1 - p0) * t
```

## 这样设计的好处

- 展示从 scalar field 提取几何的基本过程。
- 让 `vtkPolyData` 开始拥有 line cell，为后续 overlay/axes 渲染打基础。
- 只处理三角形，和 stage53 的 triangle filter 形成顺序关系。
- 算法短小，便于看懂 contour 的核心数学。

## 做了哪些简化

Stage 55 暂时不实现：

```text
多个 contour value
等值面三角化
重复交点合并
线段连接成 polyline
cell data 复制
线段 OpenGL 渲染
```

当前只实现：

```text
一个等值
三角形边线性插值
输出 line cell
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage55.cpp
```

再看源码：

```text
MiniVTK/vtkContourFilter.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解 VTK filter 如何从属性数据中提取新的几何结构。
