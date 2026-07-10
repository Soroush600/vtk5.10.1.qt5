# Stage 108 设计说明：Render To Image

## 目标

Stage 108 在离屏渲染目标基础上，加入最小图像读回对象 `vtkImageBuffer`。

这一阶段新增的核心能力是：

```text
用 vtkImageBuffer 保存 RGBA 像素
记录 image width / height / components
支持 GetPixelComponent / SetPixelComponent
vtkOffscreenRenderTarget::ReadColorImage()
把 color texture 的调试像素副本复制到 image buffer
```

本阶段仍然不调用真实 `glReadPixels()`。它先建立读回结果的数据对象边界，让后续真实 OpenGL 读回可以替换内部实现。

## 为什么这样设计

`stage107` 已经能表达离屏目标：

```text
color texture
framebuffer object
BeginRender / EndRender
```

但离屏渲染通常不是终点。应用需要把结果拿回 CPU：

```text
截图
回归测试
离屏生成缩略图
selection pass 颜色解码
后处理输入
```

Stage 108 先增加 `vtkImageBuffer`，只表达最小 RGBA 图像结果，不提前引入完整 `vtkImageData`。

## 主要接口

```text
vtkImageBuffer::Allocate(width, height, components)
vtkImageBuffer::SetPixels(width, height, components, pixels)
vtkImageBuffer::Clear()
vtkImageBuffer::GetWidth()
vtkImageBuffer::GetHeight()
vtkImageBuffer::GetComponents()
vtkImageBuffer::GetNumberOfBytes()
vtkImageBuffer::GetPixelComponent(x, y, component)
vtkImageBuffer::SetPixelComponent(x, y, component, value)
vtkOffscreenRenderTarget::ReadColorImage(image)
```

`ReadColorImage()` 从 `vtkTextureObject::GetUploadedPixelsForDebug()` 读取当前 color texture 的像素副本，复制到 `vtkImageBuffer`。

## 目前没有做什么

```text
不调用 glReadPixels()
不做上下翻转
不保存 PNG/BMP
不支持 RGB / float / depth 图像格式
不接入 vtkImageData
不做图像比较
```

这些内容会在后续阶段逐步补齐：

```text
stage109  depth texture
stage110  selection pass
stage192  regression image test
```

## 测试方法

测试覆盖：

```text
新建 image buffer 为空
offscreen target 分配后可以 BeginRender / EndRender
ReadColorImage() 能生成 RGBA 图像
图像宽高、分量数和字节数正确
默认 alpha 通道为 255
图像支持单个像素分量读写
Clear() 会清空图像
未分配 target 或空 image 指针读回失败
```

## 和真实 VTK 的对应关系

真实 VTK 的离屏读回会围绕 framebuffer、pixel buffer、image data 和 writer 展开。Stage 108 只保留最小链路：

```text
offscreen target -> color texture -> image buffer
```

这个阶段的价值是让“渲染结果”变成一个可测试的数据对象，而不仅是窗口里的像素。
