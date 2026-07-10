# Stage 6 设计说明：Multiple Actors

## 目标

Stage 6 在 Stage 5 的 Transform 基础上，明确支持一个 Renderer 中管理多个 Actor。

本阶段关注的不是新增复杂算法，而是把前面几个概念组合起来：

```text
Actor
  -> Mapper
  -> Property
  -> Transform

Renderer
  -> Actor 列表
  -> 按顺序渲染每个 Actor
```

Demo 中显示三个球体，每个 Actor 使用自己的颜色和变换。

## 为什么 VTK 需要这个概念

真实 3D 场景通常不是一个对象，而是多个对象共同组成：

```text
一个模型
多个标记点
坐标轴
辅助线
多个数据集
```

如果 Renderer 只能渲染一个 Actor，就无法表达真实场景。

VTK 的分层思想是：

```text
PolyData  ：几何数据
Mapper    ：把几何数据画出来
Property  ：显示外观
Transform ：对象位姿
Actor     ：场景里的一个可渲染实体
Renderer  ：管理一组 Actor 并渲染场景
```

Stage 6 的重点是：每个 Actor 都可以有独立的 Mapper、Property 和 Transform，而 Renderer 只负责保存和遍历它们。

## 主要变化

### `vtkRenderer`

Stage 5 中，Renderer 内部已经用 vector 保存 Actor，但没有显式提供访问接口。

Stage 6 增加：

```text
GetActor(index)
```

用于验证和学习 Actor 列表的顺序。

越界时返回空指针：

```text
renderer.GetActor(3) == 0
```

### Demo

Stage 6 的 demo 使用三个 Actor：

```text
leftActor
centerActor
rightActor
```

它们共享同一个球体数据输出，但各自拥有：

```text
独立 Mapper
独立 Property
独立 Transform
```

示例：

```text
leftActor   ：红色，向左平移
centerActor ：绿色，缩小
rightActor  ：蓝色，向右平移
```

### 测试

`Tests/test_stage06.cpp` 验证：

```text
Renderer 能保存三个 Actor
Renderer 保留添加顺序
每个 Actor 的 Transform 独立
每个 Actor 的 Property 独立
越界 GetActor 返回空指针
```

## 这样设计的好处

- 可以直观看到 Renderer 是场景容器。
- 可以看到 Actor 是“对象级状态”的集合点。
- Mapper、Property、Transform 的分工在多个 Actor 中更明显。
- 后续加入 Light、Bounds、Picker 时，已经有了多个对象的场景基础。
- Demo 比单个球体更接近真实 VTK 使用方式。

## 做了哪些简化

Stage 6 暂时不实现：

```text
Actor collection 类
RemoveActor()
RemoveAllActors()
Actor 可见性
透明对象排序
渲染层
空间裁剪
共享 Mapper 生命周期管理
```

当前 Renderer 只用一个简单 `std::vector<vtkActor*>` 保存 Actor。它不拥有 Actor 生命周期，只保存指针。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage06.cpp
```

再看：

```text
MiniVTK/vtkRenderer.h
MiniVTK/vtkActor.h
Demo/main.cpp
```

最重要的调用链是：

```text
Demo/main.cpp
  -> renderer.AddActor(&leftActor)
  -> renderer.AddActor(&centerActor)
  -> renderer.AddActor(&rightActor)
  -> vtkRenderer::Render()
  -> for each actor
  -> vtkActor::Render()
  -> actor 自己的 Transform / Property / Mapper 生效
```

