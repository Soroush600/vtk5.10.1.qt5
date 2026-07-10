# Stage 114 设计说明：Depth Peeling Lite

## 目标

Stage 114 新增教学版 `vtkDepthPeelingPass`，用多个离屏 render target 和 depth image 表达 depth peeling 的基本流程。

这一阶段新增的核心能力是：

```text
设置最大 peel 层数
按 peel 层数分配多个 offscreen render target
每个 target 都带 color texture 和 depth texture
逐层执行 render pass
每层读回一张单通道 depth image
记录最近一次 peel 层数和 renderer actor 数
统一释放 peel 资源
```

## 为什么这样设计

半透明对象只打开 alpha blend 还不够。多个透明面互相遮挡时，绘制顺序会影响最终颜色。真实 VTK 可以用 depth peeling 把透明层一层层剥离出来，再进行合成。

完整 depth peeling 涉及：

```text
上一层 depth texture
深度比较 shader
front-to-back 或 dual depth peeling
多 render target
颜色累积
终止条件
```

这些内容一次放进教学源码会太重。Stage 114 先只保留结构骨架：

```text
peel 0 -> target 0 -> depth image 0
peel 1 -> target 1 -> depth image 1
peel 2 -> target 2 -> depth image 2
```

这样读源码时可以先理解“为什么透明排序需要多 pass”，再在后续阶段逐步加入真正的深度比较和合成。

## 主要接口

```text
vtkDepthPeelingPass::SetMaximumNumberOfPeels(count)
vtkDepthPeelingPass::GetMaximumNumberOfPeels()
vtkDepthPeelingPass::Allocate(width, height)
vtkDepthPeelingPass::RenderPeels(renderer)
vtkDepthPeelingPass::ReleaseGraphicsResources()
vtkDepthPeelingPass::IsAllocated()
vtkDepthPeelingPass::GetNumberOfAllocatedPeels()
vtkDepthPeelingPass::GetDepthImage(peelIndex)
vtkDepthPeelingPass::GetLastPeelCount()
vtkDepthPeelingPass::GetLastRendererActorCount()
```

`RenderPeels()` 当前会对每个 peel target 调用一次 `renderer->RenderActors()`，并写入教学用 depth layer。后续可以把这里替换为真正的 depth peeling shader 流程。

## 和前一阶段的关系

Stage 113 加入的是 OpenGL blend 状态：

```text
opaque section       -> blend off
translucent section  -> blend on
```

Stage 114 进一步说明：即使有 blend，透明对象也可能需要多 pass 才能处理遮挡关系。

两者的关系可以理解为：

```text
alpha blend       解决透明颜色混合
depth peeling     解决透明层次顺序
```

## 目前没有做什么

```text
不做真实 shader 深度剥离
不把上一层 depth texture 输入下一层
不做颜色累积合成
不判断收敛终止
不区分 front peel / back peel
不实现 dual depth peeling
```

这些内容会在后续阶段继续拆开。

## 测试方法

测试覆盖：

```text
默认最大 peel 层数为 4
非法 target 尺寸会被拒绝
SetMaximumNumberOfPeels() 可以修改层数
Allocate() 会按层数分配 render target
每个 target 都能读回 depth image
RenderPeels() 会记录 peel count 和 renderer actor count
后续 peel 的教学 depth 值不同于第一层
越界读取 depth image 返回空指针
ReleaseGraphicsResources() 会清空所有资源
stage113 的 blend 状态测试继续保留
```

## 学习价值

这一阶段的重点是把“透明渲染不是一次 draw call”这个事实落到源码结构上。

可以重点观察：

```text
一个 pass 可以拥有自己的离屏资源
一个 pass 可以多次调用 renderer 的 actor 绘制入口
depth texture 可以作为后续 pass 的输入基础
资源释放必须覆盖每个 peel target
```

真实 VTK 的透明渲染更复杂，但它仍然离不开这些基本组件：render pass、FBO、depth texture、状态切换和多次绘制。
