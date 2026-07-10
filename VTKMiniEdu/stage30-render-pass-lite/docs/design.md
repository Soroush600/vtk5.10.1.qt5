# Stage 30 设计说明：Render Pass Lite

## 目标

Stage 30 引入最小版 render pass：

```text
vtkRenderPass
```

并让 `vtkRenderer` 支持：

```text
SetRenderPass()
GetRenderPass()
RenderActors()
```

## 为什么需要这个阶段

前面阶段中，`vtkRenderer::Render()` 直接遍历 Actor：

```text
for each actor:
  actor.Render()
```

这足够显示模型，但真实 VTK/OpenGL 后端会有更复杂的渲染流程，例如：

```text
opaque pass
translucent pass
shadow pass
selection pass
post-processing pass
```

RenderPass 的作用是把“怎么渲染这个 Renderer”抽成一个可替换对象。Stage 30 做一个极简版本，让这个概念先进入 MiniVTK。

## 主要设计

### `vtkRenderPass`

新增文件：

```text
MiniVTK/vtkRenderPass.h
```

提供：

```text
Render(vtkRenderer*)
GetRenderCount()
GetLastActorCount()
```

其中 `RenderCount` 和 `LastActorCount` 是教学辅助状态，用来测试 Renderer 是否真的把渲染交给 pass。

### `vtkRenderer`

`vtkRenderer` 新增成员：

```text
vtkRenderPass* RenderPass
```

`Render()` 的逻辑变为：

```text
ApplyLights()
如果 RenderPass 存在：
  RenderPass->Render(this)
否则：
  RenderActors()
```

`RenderActors()` 保留原来的 Actor 遍历逻辑，供默认路径和 render pass 复用。

## 这样设计的好处

- 把 Renderer 的渲染策略从 Actor 容器中拆出来。
- 为后续多 pass、选择渲染、后处理渲染打基础。
- 保留默认直接渲染路径，不影响已有 demo。
- RenderPass 源码很短，概念清楚。
- 测试可以验证 pass 是否接管渲染。

## 做了哪些简化

Stage 30 暂时不实现：

```text
vtkRenderState
pass 序列
opaque/translucent 分类
深度预 pass
后处理 framebuffer
选择 pass
多 renderer pass 管理
```

当前只实现：

```text
一个 vtkRenderPass
Renderer 可设置/清除 pass
pass 调用 renderer.RenderActors()
记录 pass 渲染次数和 actor 数量
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage30.cpp
```

它验证：

```text
Renderer 可以保存 RenderPass
设置 pass 后 Render 会委托给 pass
pass 能看到 actor 数量
清除 pass 后 Renderer 回到直接渲染路径
```

再看源码：

```text
MiniVTK/vtkRenderPass.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkActor.h
```

最重要的调用链是：

```text
renderer.Render()
  -> if RenderPass:
       RenderPass.Render(renderer)
       -> renderer.RenderActors()
     else:
       renderer.RenderActors()
```
