# Stage 57 设计说明：Plane Implicit Function

## 目标

Stage 57 新增隐函数基础：

```text
vtkImplicitFunction
vtkPlane
```

并让 `vtkClipPolyData` 使用隐函数进行点分类。

## 为什么需要这个阶段

Stage 56 把平面裁剪逻辑直接写在 `vtkClipPolyData` 里。这能说明裁剪思路，但不符合 VTK 的常见抽象。真实 VTK 中，clip filter 通常接收一个 implicit function：

```text
clip filter -> implicit function -> EvaluateFunction(point)
```

这样 clip filter 不需要知道具体是平面、球、盒子还是其它函数。

## 主要设计

### `vtkImplicitFunction`

新增文件：

```text
MiniVTK/vtkImplicitFunction.h
```

只定义一个接口：

```text
EvaluateFunction(vtkVec3 point)
```

返回值约定：

```text
>= 0 正侧 / 内侧
<  0 负侧 / 外侧
```

### `vtkPlane`

新增文件：

```text
MiniVTK/vtkPlane.h
```

保存：

```text
Origin
Normal
```

计算：

```text
dot(point - origin, normal)
```

### `vtkClipPolyData`

新增接口：

```text
SetClipFunction(vtkImplicitFunction*)
```

原来的 `SetPlane()` 保留，但内部改成配置默认 `vtkPlane`。

## 这样设计的好处

- 把几何函数和裁剪算法解耦。
- 后续可以添加 sphere、box 等 implicit function，而不改 clip filter 主流程。
- 更接近 VTK 的 filter 设计方式。
- 测试可以单独验证 plane 的 signed distance。

## 做了哪些简化

Stage 57 暂时不实现：

```text
vtkSphere implicit function
InsideOut
隐函数组合
梯度 EvaluateGradient
引用计数管理 clip function
```

当前只实现：

```text
隐函数抽象接口
平面隐函数
clip filter 使用隐函数分类点
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage57.cpp
```

再看源码：

```text
MiniVTK/vtkImplicitFunction.h
MiniVTK/vtkPlane.h
MiniVTK/vtkClipPolyData.h
```

这一阶段的重点是理解 VTK 为什么把“如何计算内外”从“如何裁剪 polydata”中分离出来。
