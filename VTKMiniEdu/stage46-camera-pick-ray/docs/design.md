# Stage 46 设计说明：Camera Pick Ray

## 目标

Stage 46 给 `vtkCamera` 加入最小拾取射线计算：

```text
ComputePickRay(displayX, displayY, width, height, origin, direction)
```

它把显示坐标转换成世界空间射线，供 picker、widget 和交互逻辑使用。

## 为什么需要这个阶段

Stage 45 完成了：

```text
world -> display
```

但鼠标交互和拾取需要反方向思考：

```text
display -> world ray
```

真实 VTK 的 picker 会根据显示坐标生成一条穿过场景的射线，再和 actor、cell 或 point 求交。Stage 46 只实现相机侧的射线生成，不在本阶段做几何求交。

## 主要设计

### 透视投影

透视模式下：

```text
origin = camera position
direction = normalize(forward + right * x + up * y)
```

窗口中心的 `x/y` 偏移为 0，所以方向正好指向 focal point。

### 平行投影

平行投影下：

```text
direction = camera forward
origin = camera position + right * x + up * y
```

也就是说，所有射线方向相同，但起点会随着显示坐标移动。这符合平行投影的观察模型。

### 显示坐标到 NDC

先把显示坐标转换到 -1..1：

```text
ndcX = displayX / width  * 2 - 1
ndcY = displayY / height * 2 - 1
```

然后结合 view angle、aspect ratio 或 parallel scale 计算射线偏移。

## 这样设计的好处

- 把 picking 的相机数学从 `vtkPicker` 中拆出来。
- 透视和平行投影的差异集中在 `vtkCamera` 内部。
- 后续 picker 可以只关心“射线与物体求交”。
- 代码仍然不依赖 OpenGL 当前矩阵状态，便于测试。

## 做了哪些简化

Stage 46 暂时不实现：

```text
矩阵求逆反投影
near/far 两点精确反投影
viewport 子区域
Y 轴原点差异配置
射线与几何求交
```

当前只实现：

```text
透视投影中心/偏移射线
平行投影偏移起点
方向归一化
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage46.cpp
```

它验证：

```text
透视模式中心射线从相机位置出发
中心射线指向 focal point
平行投影方向保持为相机 forward
平行投影不同显示位置会移动射线起点
```

再看源码：

```text
MiniVTK/vtkCamera.h
```

这一阶段的关键是理解：VTK 的拾取不是从 OpenGL “读一个物体”，而是先由相机和显示坐标构造世界空间射线。
