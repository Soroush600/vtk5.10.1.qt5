# Stage 44 设计说明：Coordinate System

## 目标

Stage 44 引入一个最小的坐标对象：

```text
vtkCoordinate
```

它用来显式表达一个三维值属于哪一种坐标系统。

## 为什么需要这个阶段

前面阶段已经有 camera matrix、picker 和 render state，但坐标概念仍然分散在不同函数里。真实 VTK 里经常需要在多种坐标之间切换：

```text
world
display
normalized display
viewport
normalized viewport
```

如果这些概念只用裸 `double x, y, z` 表示，读源码时很难判断当前值属于哪个空间。Stage 44 先把“坐标系统类型”独立出来，让后续 world/display 转换、widget 布局、orientation marker 都有共同语言。

## 主要设计

### `vtkCoordinateSystem`

新增枚举：

```text
VTK_WORLD
VTK_DISPLAY
VTK_NORMALIZED_DISPLAY
VTK_VIEWPORT
VTK_NORMALIZED_VIEWPORT
```

这些名称参考 VTK 的坐标系统概念，但只保留教学版需要的最小集合。

### `vtkCoordinate`

新增文件：

```text
MiniVTK/vtkCoordinate.h
```

核心接口：

```text
SetCoordinateSystem(...)
GetCoordinateSystem()
SetCoordinateSystemToWorld()
SetCoordinateSystemToDisplay()
SetCoordinateSystemToNormalizedDisplay()
SetValue(x, y, z)
GetValue()
GetComputedDisplayValue(width, height)
```

当前 `GetComputedDisplayValue()` 只实现一种转换：

```text
normalized display -> display
```

也就是：

```text
x_display = x_normalized * width
y_display = y_normalized * height
```

`world -> display` 需要 camera/view/projection matrix，留到 Stage 45。

## 这样设计的好处

- 坐标值和坐标系统类型绑定在一起，阅读时不容易混淆。
- 后续 widget、overlay、picker 可以复用同一个坐标表达。
- 保持实现很小，先建立概念，再逐步加入矩阵转换。
- `vtkCoordinate` 不依赖 renderer/window，方便独立测试。

## 做了哪些简化

Stage 44 暂时不实现：

```text
world 到 display 的投影
display 到 world 的反投影
viewport 子区域
reference coordinate
整数 display 坐标
相机矩阵参与计算
```

当前只实现：

```text
坐标系统枚举
三维坐标值保存
normalized display 到 display 的线性换算
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage44.cpp
```

它验证：

```text
vtkCoordinate 保存坐标系统类型
vtkCoordinate 保存三维值
normalized display 能换算成 display 像素
world 坐标不会在本阶段被强行投影
```

再看源码：

```text
MiniVTK/vtkCoordinate.h
```

这一阶段的重点是“命名空间”，不是 OpenGL 调用。把坐标空间分清楚，是理解 VTK picker、widget 和 overlay 的前提。
