# Stage 64 设计说明：Prop3D Base

## 目标

Stage 64 在 `vtkProp` 和 `vtkActor` 之间加入 `vtkProp3D`：

```text
vtkProp
  vtkProp3D
    vtkActor
```

并把 3D 对象共有的 `vtkTransform` 从 `vtkActor` 上移到 `vtkProp3D`。

## 为什么需要这个阶段

Stage 63 只说明“哪些对象可以被渲染”。但 VTK 中很多可渲染对象还具有三维空间属性：

```text
位置
旋转
缩放
模型矩阵
世界空间 bounds
```

这些能力不应该只属于 `vtkActor`。例如后续的 assembly、axes actor、volume、三维 widget representation 都需要类似能力。

所以 Stage 64 提炼 `vtkProp3D`，专门表示“参与三维场景的 prop”。

## 主要设计

新增文件：

```text
MiniVTK/vtkProp3D.h
```

`vtkProp3D` 当前包含：

```text
vtkTransform Transform
GetTransform()
IsA()
```

`vtkActor` 从：

```text
class vtkActor : public vtkProp
```

改为：

```text
class vtkActor : public vtkProp3D
```

`vtkActor::GetBounds()` 和 `vtkActor::Render()` 继续使用 transform，但 transform 的所有权已经移动到 `vtkProp3D`。

## 这样设计的好处

- 让三维空间属性进入正确的继承层级。
- 保持 `actor.GetTransform()` 这个旧接口可用，减少对前面阶段代码的扰动。
- 后续 `vtkAssembly` 可以直接继承 `vtkProp3D`。
- Renderer 将来可以区分普通 prop、3D prop 和 overlay prop。

## 做了哪些简化

Stage 64 暂时不实现：

```text
SetPosition()
SetScale()
SetOrientation()
GetMatrix()
UserMatrix
Prop3D bounds 虚函数
父子 transform 累乘
```

当前只实现：

```text
vtkProp3D 基类
Transform 上移
Actor 继承 vtkProp3D
基类 transform 影响 Actor bounds
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage64.cpp
```

再看源码：

```text
MiniVTK/vtkProp.h
MiniVTK/vtkProp3D.h
MiniVTK/vtkActor.h
```

这一阶段的重点是理解：`vtkActor` 是一种三维 prop，而不是三维空间能力本身的唯一拥有者。
