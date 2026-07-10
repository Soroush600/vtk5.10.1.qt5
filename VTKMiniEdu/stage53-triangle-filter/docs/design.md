# Stage 53 设计说明：Triangle Filter

## 目标

Stage 53 新增：

```text
vtkTriangleFilter
```

并让 `vtkPolyData` 支持最小四边形 cell。filter 会把输入四边形拆成两个三角形。

## 为什么需要这个阶段

OpenGL 渲染路径和许多几何算法都更喜欢三角形。真实 VTK 中 `vtkTriangleFilter` 会把多边形、triangle strip 等 cell 转成三角形。教学版只做最常见的一步：

```text
quad -> triangle + triangle
```

这样可以学习 filter 如何改变 cell 拓扑。

## 主要设计

### `vtkPolyData` 增加 quad

新增接口：

```text
AddQuad(a, b, c, d)
GetNumberOfQuads()
GetQuad(index)
```

quad 只保存 4 个点 id，不影响已有三角形渲染路径。

### `vtkTriangleFilter`

新增文件：

```text
MiniVTK/vtkTriangleFilter.h
```

处理流程：

```text
复制所有输入点
复制已有三角形
每个 quad 按 0-2 对角线拆成两个三角形
```

拆分规则：

```text
(p0,p1,p2,p3) -> (p0,p1,p2) + (p0,p2,p3)
```

## 这样设计的好处

- 第一次展示 filter 改变 cell 类型。
- 保持点 id 不变，便于观察拓扑变化。
- 为后续 contour、clip 等只处理三角形的算法做准备。
- 不急着支持任意多边形，源码仍然很少。

## 做了哪些简化

Stage 53 暂时不实现：

```text
任意 polygon 三角化
triangle strip
非平面 quad 处理
退化三角形删除
point data/cell data 复制
```

当前只实现：

```text
quad cell 存储
quad 到两个 triangle
已有 triangle 原样复制
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage53.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkTriangleFilter.h
```

这一阶段的重点是理解 VTK filter 可以把输入数据的 cell 结构转换成更适合渲染或后续算法的形式。
