# Stage 5 设计说明：Transform

## 目标

Stage 5 在 Stage 4 的 Actor Property 基础上，引入对象变换：

```text
平移
旋转
缩放
```

新增核心类：

```text
vtkMatrix4x4
vtkTransform
```

核心链路变成：

```text
vtkActor
  -> vtkTransform
  -> OpenGL model matrix
  -> vtkPolyDataMapper
```

## 为什么 VTK 需要这个概念

同一份几何数据可以出现在场景中的不同位置、不同大小、不同朝向。

例如一个球体网格本身可以仍然以原点为中心，但 Actor 可以决定它在场景中的显示方式：

```text
向右移动
绕 Z 轴旋转
放大两倍
```

如果把变换直接改到 `vtkPolyData` 的点坐标里，就会破坏数据和显示对象的分离。VTK 的设计是：

```text
PolyData  ：保存对象自身坐标中的几何数据
Mapper    ：负责把几何数据画出来
Actor     ：负责对象在场景中的位置、方向、大小和外观
Transform ：保存 Actor 的模型变换
```

这样同一个 Mapper 或同一份 PolyData 后续可以被多个 Actor 复用。

## 主要变化

### `vtkMatrix4x4`

新增一个极简 4x4 矩阵类，支持：

```text
Identity()
SetElement()
GetElement()
Multiply()
MultiplyPoint()
ToOpenGLColumnMajor()
```

内部用 `GetElement(row, column)` 的方式访问，方便学习矩阵含义。

传给 OpenGL 时使用 column-major 数组：

```text
glMultMatrixd(matrix)
```

### `vtkTransform`

新增一个极简变换类，内部保存 `vtkMatrix4x4`。

支持：

```text
Identity()
Translate()
Scale()
RotateZ()
TransformPoint()
GetMatrix()
```

这里只实现 Stage 5 需要的最小功能，没有实现完整 VTK Transform stack。

### `vtkActor`

Stage 5 中，Actor 增加默认 Transform：

```text
vtkTransform Transform
```

并提供：

```text
GetTransform()
```

渲染时，Actor 做：

```text
glPushMatrix()
glMultMatrixd(Transform)
Mapper->Render(Property)
glPopMatrix()
```

这样 Transform 只影响当前 Actor，不污染其他 Actor。

## 这样设计的好处

- PolyData 保持在对象局部坐标中，不被显示位置污染。
- Actor 负责“这个对象放在哪里”，职责更接近真实 VTK。
- Mapper 继续专注几何绘制，不需要知道场景位置。
- 后续支持多个 Actor 时，可以复用同一份几何数据但使用不同 Transform。
- `glPushMatrix/glPopMatrix` 清楚展示了固定管线 OpenGL 里的模型矩阵用法。

## 做了哪些简化

Stage 5 暂时不实现：

```text
RotateX / RotateY
任意轴旋转
PreMultiply / PostMultiply 模式切换
Transform 组合栈
Transform filter
父子层级 scene graph
法线矩阵修正
```

目前只保留最容易理解的：

```text
Translate
Scale
RotateZ
```

矩阵乘法采用固定顺序，目的是让源码短、行为可测。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage05.cpp
```

它说明矩阵、Transform 和 Actor Transform 应该如何工作。

再看：

```text
MiniVTK/vtkMatrix4x4.h
MiniVTK/vtkTransform.h
MiniVTK/vtkActor.h
Demo/main.cpp
```

最重要的调用链是：

```text
Demo/main.cpp
  -> actor.GetTransform()->RotateZ(...)
  -> actor.GetTransform()->Translate(...)
  -> vtkActor::Render()
  -> glPushMatrix()
  -> glMultMatrixd(actor transform)
  -> vtkPolyDataMapper::Render()
  -> glPopMatrix()
```

