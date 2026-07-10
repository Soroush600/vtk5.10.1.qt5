# Stage 42 设计说明：Render Pass Chain

## 目标

Stage 42 在 Stage 41 的 `vtkRenderState` 基础上，加入一个极简的渲染 pass 链：

```text
vtkRenderPassChain
```

它负责按顺序保存并调用多个 `vtkRenderPass`。

## 为什么需要这个阶段

Stage 30 已经引入了 `vtkRenderPass`，但当时 renderer 只能挂一个 pass。这个设计足够展示“渲染循环可以被 pass 接管”，但还不能表达真实渲染器里常见的多阶段流程：

```text
清理 framebuffer
绘制不透明物体
绘制透明物体
绘制选中高亮
绘制 overlay/axes/widget
```

真实 VTK 的渲染后端会把这些步骤拆成多个 pass 或类似 pass 的对象。Stage 42 只保留最小学习价值：先让多个 pass 能按顺序执行。

## 主要设计

### `vtkRenderPassChain`

新增文件：

```text
MiniVTK/vtkRenderPassChain.h
```

核心接口：

```text
AddPass(vtkRenderPass*)
GetNumberOfPasses()
GetPass(index)
Render(vtkRenderer*)
```

`vtkRenderPassChain::Render()` 做的事情很少：

```text
for each pass:
  pass->Render(renderer)
```

它不拥有子 pass，只保存裸指针。这和当前 MiniVTK 里 renderer 保存 actor/light 的方式一致，能把注意力集中在渲染流程调度，而不是生命周期管理。

## 这样设计的好处

- 把“一个 renderer 只有一个 pass”的限制放宽为“一个 pass 可以代表一组 pass”。
- 保持调用入口简单，后续 renderer 仍然可以只面对一个顶层 pass。
- 多阶段渲染的顺序变成显式数据结构，便于测试和阅读。
- 后续可以在链里加入 depth pass、overlay pass、selection pass，而不改 actor/mapper。

## 做了哪些简化

Stage 42 暂时不实现：

```text
pass 之间传递 framebuffer
pass enabled/disabled 开关
pass name/debug label
前置 pass / 后置 pass 分类
透明排序
多 render state 参数
```

当前只实现：

```text
保存 pass 列表
按添加顺序调用 pass
记录 pass chain 自己的 RenderCount
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage42.cpp
```

它验证：

```text
AddPass() 会保存所有 pass
GetPass() 保留添加顺序
Render() 会调用每个 pass
每个 pass 都收到同一个 renderer
```

再看源码：

```text
MiniVTK/vtkRenderPassChain.h
MiniVTK/vtkRenderPass.h
MiniVTK/vtkRenderer.h
```

这一阶段的重点不是 OpenGL API，而是 VTK 风格渲染器如何把“渲染一帧”拆成可组合的小步骤。
