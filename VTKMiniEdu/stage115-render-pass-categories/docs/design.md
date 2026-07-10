# Stage 115 设计说明：Render Pass Categories

## 目标

Stage 115 新增 `vtkRenderPassCollection`，把 render pass 按渲染类别组织起来：

```text
OpaquePass
TranslucentPass
OverlayPass
```

这一阶段新增的核心能力是：

```text
按类别添加 pass
统计全部 pass 数量
统计某一类别的 pass 数量
按类别和索引取回 pass
只渲染指定类别
清空所有类别
```

## 为什么这样设计

前面几个阶段已经引入了多种 pass：

```text
普通 vtkRenderPass
vtkTranslucentPass
vtkSelectionPass
vtkDepthPeelingPass
```

如果所有 pass 只放在一个线性列表中，代码只能表达“先后顺序”，很难表达“这个 pass 属于哪一种渲染阶段”。

真实 VTK 渲染流程中经常需要区分：

```text
不透明几何
半透明几何
overlay / annotation
selection
shadow / depth / image pass
```

Stage 115 先把最常见的三类提炼出来，让后续阶段可以继续扩展。

## 主要接口

```text
vtkRenderPassCollection::AddPass(category, pass)
vtkRenderPassCollection::GetNumberOfPasses()
vtkRenderPassCollection::GetNumberOfPasses(category)
vtkRenderPassCollection::GetPass(category, index)
vtkRenderPassCollection::RenderCategory(category, renderer)
vtkRenderPassCollection::Clear()
```

类别枚举：

```text
vtkRenderPassCollection::OpaquePass
vtkRenderPassCollection::TranslucentPass
vtkRenderPassCollection::OverlayPass
```

## 和 vtkRenderPassChain 的区别

`vtkRenderPassChain` 仍然保留，它表达的是：

```text
pass0 -> pass1 -> pass2
```

`vtkRenderPassCollection` 表达的是：

```text
OpaquePass       -> pass list
TranslucentPass  -> pass list
OverlayPass      -> pass list
```

也就是说：

```text
chain      关注顺序
collection 关注类别
```

后续如果需要更完整的渲染器，可以先按类别取出 pass，再决定每个类别内部的执行顺序。

## 目前没有做什么

```text
不自动把 actor 分配给 pass
不替 renderer 管理完整帧渲染
不合并 selection / shadow / depth pass 类别
不处理 pass 之间的数据依赖
不拥有 pass 生命周期
```

`vtkRenderPassCollection` 只保存裸指针引用，和前面教学阶段的轻量风格一致。它不负责 new/delete。

## 测试方法

测试覆盖：

```text
新 collection 初始为空
可以分别添加 opaque / translucent / overlay pass
总 pass 数量正确
每个类别的 pass 数量正确
可以按类别取回 pass
越界取 pass 返回空指针
RenderCategory() 只调用指定类别中的 pass
Clear() 会清空所有类别
stage114 的 depth peeling 测试继续保留
```

## 学习价值

这一阶段的重点是把“渲染流程”从单纯函数调用推进到“分阶段组织”。

可以重点观察：

```text
renderer 不必知道所有 pass 的具体类型
pass 可以先按渲染目的分类
分类对象不直接操作 OpenGL
分类对象只负责组织和调度
```

这对应真实 VTK 中 render pass 系统的一个重要设计：复杂渲染效果不是靠一个巨大 renderer 完成，而是由多个职责清晰的 pass 组合出来。
