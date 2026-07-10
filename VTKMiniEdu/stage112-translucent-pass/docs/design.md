# Stage 112 设计说明：Translucent Pass

## 目标

Stage 112 新增轻量 `vtkTranslucentPass`，把 renderer 中的 actor 按材质透明度分为不透明对象和半透明对象。

这一阶段新增的核心能力是：

```text
vtkProperty 保存 opacity
opacity < 1.0 的 actor 被视为 translucent
opacity == 1.0 的 actor 被视为 opaque
隐藏 actor 不参与渲染分类
render pass 先记录 opaque actor，再记录 translucent actor
渲染顺序先 opaque，后 translucent
```

## 为什么这样设计

真实 VTK 的渲染并不是把所有 prop 简单顺序画完。半透明对象需要和不透明对象分开处理，因为它们通常涉及：

```text
alpha blend
depth write / depth test 状态
按相机距离排序
depth peeling
多 pass 合成
```

如果一开始就实现完整透明渲染，源码会突然变厚，不利于学习。Stage 112 只先建立最小概念：renderer 调用一个 pass，pass 负责把对象分组，并决定绘制顺序。

## 主要接口

```text
vtkProperty::SetOpacity(value)
vtkProperty::GetOpacity()
vtkProperty::IsTranslucent()

vtkTranslucentPass::Render(renderer)
vtkTranslucentPass::GetLastOpaqueCount()
vtkTranslucentPass::GetLastTranslucentCount()
vtkTranslucentPass::GetLastSkippedCount()
vtkTranslucentPass::GetOpaqueActor(index)
vtkTranslucentPass::GetTranslucentActor(index)
```

`SetOpacity()` 会把输入值限制在 0.0 到 1.0 之间。这样上层代码不需要反复处理非法透明度。

## 和前一阶段的关系

Stage 111 关注 selection pass，把离屏选择和像素 id 解码封装成 `vtkHardwareSelector`。

Stage 112 回到普通渲染 pass，补上一个真实 VTK 中非常重要的分层思想：

```text
renderer -> render pass -> opaque props -> translucent props
```

为了让 `vtkRenderer::SetRenderPass()` 能真正调用派生 pass，本阶段把 `vtkRenderPass::Render()` 改为 `virtual`。这是 render pass 体系自然需要的 C++ 多态入口。

## 目前没有做什么

```text
不启用 glBlend
不修改 OpenGL depth mask
不做半透明对象按深度排序
不做 weighted blended OIT
不做 depth peeling
不改变 shader 输出 alpha
```

这些内容会继续拆到后续阶段：

```text
stage113  alpha blend state
stage114  depth peeling lite
stage115  render pass categories
```

## 测试方法

测试覆盖：

```text
opacity 默认为 1.0 的 actor 被归为 opaque
opacity 小于 1.0 的 actor 被归为 translucent
隐藏 actor 被跳过
opacity 等于 1.0 的边界值仍然是不透明
opaque/translucent 列表保持 actor 插入顺序
越界读取 actor 返回空指针
命令行解析能力继续保留
```

## 学习价值

这一阶段的重点不是视觉效果，而是源码结构：

```text
vtkProperty 只描述材质状态
vtkActor 持有 property
vtkRenderer 持有 actor 列表和 pass 入口
vtkTranslucentPass 决定当前渲染阶段该画哪些 actor
```

这对应真实 VTK 中“渲染策略从 renderer 中拆出去”的设计方向。后续加入 blend、depth peeling 或更多 pass 时，代码可以继续沿这个入口扩展，而不是把所有 OpenGL 状态都塞进 renderer。
