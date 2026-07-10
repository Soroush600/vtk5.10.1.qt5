# Stage 15 设计说明：Picker

## 目标

Stage 15 在 Stage 14 的事件系统基础上，引入一个极简 picker：

```text
vtkPicker
```

本阶段支持：

```text
PickRay(origin, direction, renderer)
GetActor()
```

也就是：给定一条世界空间射线，遍历 Renderer 中的 Actor，判断射线是否击中某个 Actor。

## 为什么 VTK 需要这个概念

交互式 3D 程序经常需要“点选对象”：

```text
鼠标点击模型
选中某个 Actor
显示属性面板
高亮选中对象
拾取点、线、面
```

真实 VTK 中，picker 是交互系统和场景对象之间的重要桥梁。

典型关系是：

```text
Interactor 接收鼠标事件
Picker 根据鼠标位置计算射线
Renderer 提供场景 Actor
Picker 判断哪个 Actor 被选中
```

Stage 15 只实现最小版本：不处理屏幕坐标，只接收已经给定的世界空间射线。

## 主要变化

### `vtkPicker`

新增 `vtkPicker.h`。

提供：

```text
PickRay(vtkVec3 origin, vtkVec3 direction, vtkRenderer* renderer)
GetActor()
```

`PickRay()` 做的事情：

```text
清空上一次选中结果
遍历 renderer 中的所有 actor
让 actor 的 mapper 更新输入数据
读取 actor 的 polydata
把点坐标通过 actor transform 转到世界坐标
计算一个近似包围球
做射线-球相交
保存最近命中的 actor
```

### 近似包围球

Stage 15 暂时没有系统的 bounds 类，所以 picker 使用临时近似方式：

```text
center = 所有世界坐标点的平均值
radius = center 到所有点的最大距离
```

这不是精确 bounds，但足够展示 picking 的基本流程。

## 这样设计的好处

- 可以看到 picker 如何依赖 Renderer 的 Actor 列表。
- 可以看到 picker 如何读取 Actor 的 Mapper 输入数据。
- 可以看到 Actor Transform 对 picking 的影响。
- 为 Stage 16 的 Bounding Box 做准备。
- 源码保持很短，便于理解 picking 主流程。

## 做了哪些简化

Stage 15 暂时不实现：

```text
屏幕坐标到世界射线的反投影
精确三角形相交
包围盒类
硬件 picking
多 renderer picking
pick position
pick normal
cell id / point id
拾取优先级
```

当前只支持：

```text
世界空间射线
Actor 级别拾取
近似包围球相交
返回最近命中的 Actor
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage15.cpp
```

它验证：

```text
射线穿过平移后的 Actor 时命中
射线偏离 Actor 时 miss
miss 后清空 picked actor
```

再看：

```text
MiniVTK/vtkPicker.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkActor.h
MiniVTK/vtkTransform.h
```

最重要的调用链是：

```text
picker.PickRay(origin, direction, renderer)
  -> renderer.GetActor(i)
  -> actor.GetMapper()->Update()
  -> mapper.GetInput()
  -> actor.GetTransform()->TransformPoint(...)
  -> 射线-包围球相交
  -> picker.GetActor()
```

