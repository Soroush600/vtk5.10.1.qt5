# Stage 16 设计说明：Bounding Box

## 目标

Stage 16 在 Stage 15 的 picker 基础上，把“包围范围”提炼成一个明确的小对象：

```text
vtkBoundingBox
```

本阶段支持三层 bounds：

```text
vtkPolyData::GetBounds()
vtkActor::GetBounds()
vtkRenderer::ComputeVisiblePropBounds()
```

也就是：

```text
数据集能计算自己的局部包围盒
Actor 能把局部包围盒转换到世界坐标
Renderer 能合并场景中所有 Actor 的包围盒
```

## 为什么需要这个阶段

Stage 15 的 picker 为了判断射线是否命中 Actor，临时计算了一个近似包围球。这个做法能演示 picking 流程，但它有两个问题：

```text
包围范围的概念藏在 picker 内部
其他模块不能复用
表达不出 VTK 中常见的 bounds 语义
```

真实 VTK 里，bounds 是很多功能的基础：

```text
ResetCamera
裁剪范围估算
可见对象范围计算
拾取加速
LOD 判断
场景布局
```

所以 Stage 16 先实现最基础的轴对齐包围盒，让后续阶段可以在这个概念上继续扩展。

## 主要设计

### `vtkBoundingBox`

新增 `MiniVTK/vtkBoundingBox.h`。

它只保存两个点：

```text
Min
Max
```

并提供：

```text
Reset()
AddPoint(point)
AddBox(box)
IsValid()
GetMin()
GetMax()
GetCenter()
```

这个类不负责渲染，也不依赖 OpenGL。它只是一个很小的数据结构，用来集中表达“空间范围”。

### `vtkPolyData::GetBounds()`

`vtkPolyData` 遍历自己的点数组，把每个点加入 `vtkBoundingBox`：

```text
for each point:
  bounds.AddPoint(point)
```

这里得到的是局部坐标系下的 bounds，也就是 mesh 自己的原始坐标范围。

### `vtkActor::GetBounds()`

`vtkActor` 的 bounds 需要考虑模型变换。

实现流程是：

```text
让 mapper 更新输入数据
取得 polydata 的局部 bounds
枚举局部包围盒的 8 个角点
用 actor transform 把 8 个角点变换到世界坐标
重新合成世界坐标 bounds
```

为什么要变换 8 个角点，而不是只变换 min/max 两个点：

```text
平移时只变换 min/max 看起来可行
但旋转、缩放后，新的最小值和最大值不一定来自原来的 min/max 两个点
枚举 8 个角点是更通用的写法
```

### `vtkRenderer::ComputeVisiblePropBounds()`

`vtkRenderer` 遍历自己的 Actor 列表：

```text
for each actor:
  sceneBounds.AddBox(actor.GetBounds())
```

这样 Renderer 就能给出整个场景的世界坐标包围盒。

## 这样设计的好处

- 把 bounds 从 picker 的临时逻辑中独立出来，后续功能可以复用。
- `vtkPolyData`、`vtkActor`、`vtkRenderer` 各自只负责自己层级的范围计算。
- 通过 8 个角点变换，保留了对平移、旋转、缩放的基本支持。
- `vtkBoundingBox` 足够小，适合先学习 bounds 概念，不被真实 VTK 的缓存和管线细节淹没。
- 为后续 `ResetCamera`、裁剪范围、拾取优化打基础。

## 做了哪些简化

Stage 16 暂时不实现：

```text
bounds 缓存
bounds 的 ModifiedTime
空数据的复杂错误处理
Prop3D 抽象层
多 renderer bounds 策略
根据 bounds 自动 ResetCamera
裁剪范围计算
```

当前只实现：

```text
轴对齐包围盒
点集局部 bounds
Actor 世界 bounds
Renderer 场景 bounds 合并
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage16.cpp
```

它验证：

```text
vtkPolyData 能根据点计算局部 bounds
vtkActor 的 bounds 会受到 transform 影响
vtkRenderer 能合并多个 actor 的 bounds
```

再看源码：

```text
MiniVTK/vtkBoundingBox.h
MiniVTK/vtkPolyData.h
MiniVTK/vtkActor.h
MiniVTK/vtkRenderer.h
```

最重要的调用链是：

```text
renderer.ComputeVisiblePropBounds()
  -> actor.GetBounds()
  -> mapper.Update()
  -> polyData.GetBounds()
  -> transform.TransformPoint(8 个角点)
  -> sceneBounds.AddBox(actorBounds)
```
