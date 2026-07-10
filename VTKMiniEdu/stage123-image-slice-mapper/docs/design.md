# Stage 123 设计说明：Image Slice Mapper

## 目标

Stage 123 在 `vtkImageData` 的基础上加入轻量 `vtkImageSliceMapper`。

这一阶段的目标不是完整显示医学图像，而是先把一张三维规则图像中的某个 Z 向切片提取出来：

```text
vtkImageData -> vtkImageSliceMapper -> slice corners / bounds / scalar range
```

这一阶段新增的核心能力是：

```text
保存输入 vtkImageData
保存当前 Z 向 slice index
从 image 的 origin / spacing / dimensions 计算切片四个角点
计算当前切片 bounds
扫描当前切片的 scalar minimum / maximum
拒绝无输入和越界切片
```

## 为什么这样设计

Stage 121 和 Stage 122 已经让 `vtkImageData` 具备了两类信息：

```text
拓扑：dimensions、points、cells、scalar values
几何：origin、spacing、GetPoint(i,j,k)、bounds
```

但图像数据要进入渲染路径，还需要一个 mapper 把数据集翻译成可显示的几何。

真实 VTK 中，image mapper / image actor / image slice 体系会处理：

```text
切片方向
切片范围
纹理上传
标量到颜色映射
相机朝向
采样与插值
```

Stage 123 只提炼最核心的一步：

```text
从三维 image 中取出一张 Z 平面切片，并计算它在世界坐标中的四个角。
```

## 主要接口

```text
vtkImageSliceMapper::SetInputData(image)
vtkImageSliceMapper::GetInput()
vtkImageSliceMapper::SetSliceIndex(k)
vtkImageSliceMapper::GetSliceIndex()
vtkImageSliceMapper::UpdateSlice()
vtkImageSliceMapper::GetNumberOfSlicePoints()
vtkImageSliceMapper::GetSlicePoint(index)
vtkImageSliceMapper::GetSliceBounds()
vtkImageSliceMapper::GetScalarMinimum()
vtkImageSliceMapper::GetScalarMaximum()
```

`UpdateSlice()` 是当前阶段的关键入口。它会检查输入和 slice index，然后刷新内部缓存的切片角点、bounds 和标量范围。

## 切片角点

当前阶段只支持 Z 向切片。对于第 `k` 层，四个角点是：

```text
(0,      0,      k)
(dimX-1, 0,      k)
(dimX-1, dimY-1, k)
(0,      dimY-1, k)
```

这些点不会直接从数组中读取坐标，而是调用 `vtkImageData::GetPoint(i,j,k)`：

```text
point(i,j,k) = origin + (i,j,k) * spacing
```

这样可以继续强调 `vtkImageData` 的隐式几何特点：

```text
vtkPolyData   通常显式保存点坐标
vtkImageData  通常根据 index、origin、spacing 推导点坐标
```

## 标量范围

`vtkImageSliceMapper` 会扫描当前切片上的所有 `i/j` 标量值，并记录：

```text
ScalarMinimum
ScalarMaximum
```

这一步为后续 image color mapping 做准备。

真实 VTK 中，标量范围会影响 lookup table、window/level 或 transfer function。当前阶段先只保存范围，不做颜色映射。

## bounds 计算

切片 bounds 由四个角点组成：

```text
bounds.AddPoint(corner0)
bounds.AddPoint(corner1)
bounds.AddPoint(corner2)
bounds.AddPoint(corner3)
```

因为当前只支持正 spacing，所以 bounds 的 min/max 与角点范围一致。

## 和前一阶段的关系

Stage 122 建立了：

```text
image origin
image spacing
image point coordinate
image bounds
```

Stage 123 在此基础上加入：

```text
image slice mapper
slice corner points
slice bounds
slice scalar range
```

这表示 MiniVTK 开始从“保存图像数据”进入“把图像数据翻译成可渲染内容”的阶段。

## 目前没有做什么

```text
不支持 X/Y 方向切片
不支持 arbitrary reslice
不支持纹理上传
不支持 lookup table 颜色映射
不支持 window/level
不支持 image actor
不支持真实 OpenGL 绘制图像切片
```

这些内容会继续拆到后续阶段。

## 测试方法

测试覆盖：

```text
无输入时 UpdateSlice() 失败
有效输入和有效 slice index 可以更新切片
slice index 可以保存
切片包含四个角点
角点坐标来自 image origin / spacing / dimensions
当前切片 scalar minimum / maximum 正确
切片 bounds 有效
越界 slice index 会失败
stage121 / stage122 的 image data 测试继续保留
```

## 学习价值

这一阶段的重点是理解 mapper 的角色：

```text
DataObject / DataSet 负责保存数据
Mapper 负责把数据翻译成渲染端需要的形式
```

对于源码阅读，它对应一个非常重要的问题：

```text
为什么 vtkImageData 自己不直接负责显示？
```

答案是：VTK 把数据表达和渲染翻译拆开。`vtkImageData` 只描述规则数据；`vtkImageSliceMapper` 才开始决定如何取切片、如何计算显示范围、后续如何交给 OpenGL。

Stage 123 先只做 CPU 侧的切片几何和标量范围，为后续颜色映射、纹理对象和 image actor 铺路。
