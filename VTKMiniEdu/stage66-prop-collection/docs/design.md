# Stage 66 设计说明：Prop Collection

## 目标

Stage 66 新增最小 `vtkPropCollection`：

```text
vtkPropCollection
vtkRenderer::GetViewProps()
```

让 renderer 开始拥有一个面向 `vtkProp` 的可渲染对象集合。

## 为什么需要这个阶段

前面 renderer 主要维护：

```text
std::vector<vtkActor*> Actors
```

这能满足单一 actor 场景，但不适合后续的 axes、orientation marker、overlay、widget representation 等对象。

真实 VTK 的 renderer 面向 prop 集合。Stage 66 先加入集合对象，让 `AddActor()` 同时把 actor 放入 view props。

## 主要设计

新增文件：

```text
MiniVTK/vtkPropCollection.h
```

当前接口：

```text
AddItem(vtkProp*)
GetNumberOfItems()
GetItemAsObject(index)
RemoveAllItems()
```

`vtkRenderer` 新增：

```text
vtkPropCollection ViewProps
GetViewProps()
```

`AddActor()` 现在做两件事：

```text
Actors.push_back(actor)
ViewProps.AddItem(actor)
```

## 这样设计的好处

- Renderer 开始从 Actor 专用列表过渡到 Prop 集合。
- 保留 `GetActor()`、`GetNumberOfActors()`，前面 stage 和旧测试不用大改。
- 集合本身非常薄，学习者能直接看到对象组织方式。
- 后续可以让 axes、assembly、widget representation 都进入同一个 view props。

## 做了哪些简化

Stage 66 暂时不实现：

```text
vtkCollection 基类
遍历器对象
RemoveItem()
引用计数
重复元素检查
renderer 完全改用 ViewProps 渲染
```

当前只实现：

```text
vector 保存 vtkProp*
按下标读取 prop
Renderer 暴露 ViewProps
AddActor 同步写入 ViewProps
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage66.cpp
```

再看源码：

```text
MiniVTK/vtkPropCollection.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkProp.h
```

这一阶段的重点是理解：renderer 不应该只保存 actor，而应该保存更抽象的 prop 集合。
