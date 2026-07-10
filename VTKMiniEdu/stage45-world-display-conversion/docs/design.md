# Stage 45 设计说明：World Display Conversion

## 目标

Stage 45 让 `vtkCoordinate` 支持最小的世界坐标到显示坐标转换：

```text
world -> clip -> normalized device coordinate -> display
```

新增接口：

```text
vtkCoordinate::GetComputedDisplayValue(vtkCamera*, width, height)
```

## 为什么需要这个阶段

Stage 44 只把坐标系统命名出来，`world` 坐标不会真正投影到屏幕。真实 VTK 中，picker、widget、标注、orientation marker 都需要在世界坐标和显示坐标之间转换。

这一阶段先做单向转换：

```text
world -> display
```

这样可以观察 VTK 对 OpenGL 投影流程的封装思路：上层对象不直接调用 `glProject`，而是通过 camera 的矩阵完成同样的数学过程。

## 主要设计

### 复用 `vtkCamera` 矩阵

`vtkCamera` 已经能生成：

```text
GetViewMatrix()
GetProjectionMatrix(aspect)
GetCompositeProjectionMatrix(aspect)
```

Stage 45 在 `vtkCoordinate` 中使用 composite matrix：

```text
clip = projection * view * world
```

`vtkMatrix4x4::MultiplyPoint()` 会处理透视除法，得到 NDC。

### NDC 到 display

NDC 的范围是：

```text
x: -1..1
y: -1..1
z: -1..1
```

显示坐标转换为：

```text
x_display = (x_ndc + 1) * 0.5 * width
y_display = (y_ndc + 1) * 0.5 * height
z_display = (z_ndc + 1) * 0.5
```

`z_display` 保持在 0..1 范围，用来表示深度值。

## 这样设计的好处

- 把 OpenGL 投影管线变成可读的 C++ 封装。
- 复用已有 camera matrix，不重复维护投影参数。
- `vtkCoordinate` 可以同时处理 display、normalized display 和 world 坐标。
- 后续 camera pick ray 可以基于相反方向的 display -> world 继续扩展。

## 做了哪些简化

Stage 45 暂时不实现：

```text
display -> world 反投影
viewport 子区域
Y 轴方向差异配置
矩阵求逆
剪裁范围外点的过滤
```

当前只实现：

```text
world 到 display 的单向投影
normalized display 继续保持线性换算
z 深度映射到 0..1
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage45.cpp
```

它验证：

```text
默认相机看向世界原点时，原点投影到窗口中心
投影后的深度在 0..1 范围
normalized display 的旧行为仍然可用
```

再看源码：

```text
MiniVTK/vtkCoordinate.h
MiniVTK/vtkCamera.h
MiniVTK/vtkMatrix4x4.h
```

这一阶段的重点是理解 OpenGL 矩阵管线如何被 VTK 风格对象封装起来。
