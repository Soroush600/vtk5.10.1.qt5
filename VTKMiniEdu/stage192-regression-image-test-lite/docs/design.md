# Stage 192 设计说明：Regression Image Test Lite

## 目标

Stage 192 加入一个最小回归图像比较器：

```text
vtkRegressionImageTestLite
```

它比较两张 `vtkImageBuffer` 图像，统计不同像素数量和最大通道差，并根据容差判断测试是否通过。

## 为什么这样设计

真实 VTK 的渲染回归测试通常会把当前渲染结果和基准图像比较。完整系统会包含图像文件读写、测试服务器、差异图输出和平台容差管理。

本阶段只保留最核心的问题：

```text
baseline image + test image -> 差异统计 -> pass/fail
```

这样可以先理解图像回归测试的判断逻辑，而不被 PNG 编码、测试平台和文件管理细节干扰。

## 新增类

新增：

```text
vtkRegressionImageTestLite
```

核心接口：

```text
SetPixelTolerance(value)
GetPixelTolerance()
SetComponentTolerance(value)
GetComponentTolerance()
Compare(baseline, test)
GetDifferentPixelCount()
GetMaximumDifference()
```

## 方法

`Compare()` 会先检查图像尺寸和通道数是否一致：

```text
width
height
components
```

一致后逐像素比较所有 component：

```text
diff = abs(baseline - test)
MaximumDifference = max(diff)
DifferentPixelCount = 有任意 component 不同的像素数量
```

最终同时满足下面两个条件才通过：

```text
DifferentPixelCount <= PixelTolerance
MaximumDifference <= ComponentTolerance
```

## 这样做的好处

- 复用已有 `vtkImageBuffer`，不引入图片文件格式。
- 把回归测试的核心判断规则独立出来。
- 能解释 VTK 渲染测试为什么需要像素容差和通道容差。
- 后续可以接入 offscreen render target 的读回图像。
- 测试可以直接构造小图像，验证比较逻辑。

## 测试覆盖

测试验证：

- 完全相同图像应通过。
- 完全相同图像的不同像素数为 0。
- 完全相同图像的最大通道差为 0。
- 小差异在容差内时应通过。
- 能统计不同像素数量。
- 能统计最大通道差。
- 超出通道容差时应失败。
- 图像尺寸不一致时应失败。

## 和前面阶段的关系

Stage 125：

```text
vtkImageBuffer -> 保存像素数据
```

Stage 157：

```text
vtkOffscreenRenderTarget -> 读回离屏颜色图像
```

Stage 192：

```text
vtkRegressionImageTestLite -> 比较当前图像和基准图像
```

这三个阶段合起来，就是一个极简的渲染回归测试链路。

## 本阶段边界

本阶段刻意不做：

- 不读写 PNG。
- 不生成差异图。
- 不管理 baseline 文件目录。
- 不处理不同显卡或驱动的复杂容差策略。
- 不自动调用 render window。
- 不上传测试结果。

这些属于完整测试框架的问题，后续如果需要可以单独扩展。
