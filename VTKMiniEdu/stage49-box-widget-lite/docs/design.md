# Stage 49 设计说明：Box Widget Lite

## 目标

Stage 49 新增一个极简盒子交互对象：

```text
vtkBoxWidget
```

它继承 `vtkWidget`，保存一个包围盒，并响应左键拖拽，累计显示平面上的位移。

## 为什么需要这个阶段

Stage 48 只有 widget 基类，能说明“widget 可以消费事件”，但没有具体交互对象。真实 VTK 中的 `vtkBoxWidget` 常用于：

```text
显示数据范围
交互式移动/缩放/旋转一个盒子
驱动裁剪或变换
```

教学版不直接复刻完整 `vtkBoxWidget`，只保留最核心的学习点：widget 拿到鼠标事件后维护自己的交互状态。

## 主要设计

### `vtkBoxWidget`

新增文件：

```text
MiniVTK/vtkBoxWidget.h
```

核心状态：

```text
vtkBoundingBox Bounds
bool Dragging
int LastX / LastY
vtkVec3 Translation
```

核心接口：

```text
SetBounds()
GetBounds()
GetTranslation()
GetDragging()
HandleEvent()
```

### 拖拽模型

事件处理规则：

```text
LeftButtonPress   -> 开始拖拽，记录鼠标位置
MouseMove         -> 如果正在拖拽，累计 dx/dy 到 Translation
LeftButtonRelease -> 停止拖拽
```

当前的 `Translation` 是显示坐标位移，不是世界坐标变换。这样做是为了把 widget 状态机和相机/矩阵转换分开学习。

## 这样设计的好处

- 从抽象 widget 过渡到具体 widget。
- 用很少代码展示 widget 如何维护拖拽状态。
- 保留 bounds 概念，为后续 box representation、clip plane、transform widget 做准备。
- 不引入复杂 3D handle 拾取，源码仍然容易阅读。

## 做了哪些简化

Stage 49 暂时不实现：

```text
盒子线框 actor
角点/边/面 handle
3D 拾取
世界空间平移
缩放和旋转
widget representation
```

当前只实现：

```text
保存包围盒
左键拖拽状态
显示坐标位移累计
事件消费沿用 vtkWidget
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage49.cpp
```

它验证：

```text
box widget 保存有效 bounds
鼠标拖拽会累计 translation
释放鼠标后停止 dragging
```

再看源码：

```text
MiniVTK/vtkBoxWidget.h
MiniVTK/vtkWidget.h
```

这一阶段的重点是理解 VTK widget 的状态机雏形，而不是完整可视化表现。
