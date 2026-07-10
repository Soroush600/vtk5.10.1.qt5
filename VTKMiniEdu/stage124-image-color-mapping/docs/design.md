# Stage 124 设计说明：Image Color Mapping

## 目标

Stage 124 在 `vtkImageData` 和 `vtkImageSliceMapper` 之后加入轻量 `vtkImageColorMapper`。

这一阶段的核心目标是把一张 Z 向 image slice 的标量值转换成可上传给纹理的 RGBA 像素：

```text
vtkImageData -> vtkImageColorMapper -> RGBA pixels
```

当前仍然是 CPU 侧教学实现，不进入真实 OpenGL 纹理绘制。

## 为什么这样设计

Stage 123 已经解决了“取出哪一张切片”和“切片在空间中在哪里”的问题。

但 OpenGL 不能直接显示 `double scalar`。渲染前通常要先完成一次映射：

```text
scalar value -> normalized value -> color -> RGBA bytes
```

真实 VTK 中，这部分会牵涉 lookup table、window/level、texture object、image actor 和 shader。Stage 124 只保留最容易观察的一段：

```text
一层 scalar image 变成一张 RGBA 灰度图
```

## 主要接口

```text
vtkImageColorMapper::SetInputData(image)
vtkImageColorMapper::SetSliceIndex(k)
vtkImageColorMapper::SetColorWindowLevel(window, level)
vtkImageColorMapper::UpdateColors()
vtkImageColorMapper::GetWidth()
vtkImageColorMapper::GetHeight()
vtkImageColorMapper::GetNumberOfPixels()
vtkImageColorMapper::GetPixelComponent(x, y, component)
vtkImageColorMapper::GetScalarMinimum()
vtkImageColorMapper::GetScalarMaximum()
```

`UpdateColors()` 会检查输入和 slice index，然后扫描当前切片并生成 RGBA 像素缓存。

## 默认灰度映射

没有设置 window/level 时，mapper 使用当前切片的最小值和最大值作为范围：

```text
rangeMin = slice scalar minimum
rangeMax = slice scalar maximum
t = (scalar - rangeMin) / (rangeMax - rangeMin)
gray = t * 255
rgba = (gray, gray, gray, 255)
```

因此当前切片的最小标量会变成黑色，最大标量会变成白色。

## Window / Level

`SetColorWindowLevel(window, level)` 用固定窗口替代自动范围：

```text
rangeMin = level - window / 2
rangeMax = level + window / 2
```

这对应医学图像阅读中常见的 window/level 概念。当前阶段只实现线性灰度，不实现窗宽窗位 UI。

## 和前一阶段的关系

Stage 123 提供：

```text
slice index
slice bounds
slice scalar range
```

Stage 124 加入：

```text
slice width / height
RGBA pixel buffer
scalar to grayscale mapping
window / level remapping
```

这样 image 数据已经具备进入纹理上传前的最小 CPU 数据形态。

## 目前没有做什么

```text
不支持彩色 lookup table
不支持多 component image
不支持透明度映射
不支持纹理上传
不支持 image actor
不支持 shader 采样
不支持真实窗口中显示 image slice
```

这些内容适合继续拆到后续 stage。

## 测试方法

测试覆盖：

```text
无输入时 UpdateColors() 失败
有效 image 和 slice index 可以生成 RGBA 像素
width / height 等于 image 的 x/y dimensions
像素数量等于 width * height
保留当前切片 scalar minimum / maximum
最小标量映射为黑色
最大标量映射为白色
alpha 固定为 255
越界像素读取返回 0
window / level 会改变灰度映射结果
越界 slice index 会失败
```

## 学习价值

这一阶段把 VTK 图像渲染链路中的一个关键转换单独拿出来：

```text
数据数组不是最终显示内容，mapper 需要把它转换成渲染后端能消费的数据。
```

对于学习 VTK 对 OpenGL 的封装，这一步对应 texture 上传之前的准备工作。后续如果加入 `vtkTextureObject` 对 image 的上传，就可以把这里生成的 RGBA buffer 直接作为输入。
