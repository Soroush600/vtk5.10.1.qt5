# Stage 93 设计说明：Render Window Size DPI

## 目标

Stage 93 让 `vtkRenderWindow` 显式区分两组尺寸：

```text
逻辑窗口尺寸：窗口系统报告的宽高
framebuffer 像素尺寸：OpenGL 实际绘制目标的宽高
```

在普通 1x 显示器上，两者通常相等；在高 DPI 或缩放显示器上，framebuffer 像素尺寸可能大于逻辑窗口尺寸。

## 为什么需要这个阶段

前面的 viewport 计算直接使用窗口宽高：

```text
viewport pixel = normalized viewport * window size
```

这对 1x 显示器足够，但无法表达高 DPI 场景。OpenGL 的 `glViewport()` 接收的是 framebuffer 像素，不是 UI 逻辑单位。Stage 93 把这个区别提前显式化，后续坐标转换、拾取和屏幕空间标记才有清晰基础。

## 主要设计

`vtkRenderWindow` 新增查询接口：

```text
GetWindowWidth()
GetWindowHeight()
GetFramebufferWidth()
GetFramebufferHeight()
```

教学测试中新增：

```text
SetPixelRatioForTesting(xRatio, yRatio)
```

它用来模拟高 DPI 环境。例如：

```text
window = 800 x 600
pixel ratio = 2 x 2
framebuffer = 1600 x 1200
```

renderer 的归一化 viewport 继续保存在 `vtkRenderer` 中，但 `vtkWin32OpenGLRenderWindow::ApplyRendererViewport()` 改为使用 framebuffer 像素计算最终 viewport。

## 这样设计的好处

- 逻辑窗口尺寸和 OpenGL 绘制尺寸不再混在一起。
- renderer 仍只关心归一化 viewport，保持接口简单。
- render window 作为平台窗口抽象，负责把窗口系统尺寸翻译成 framebuffer 像素。
- 测试不需要真实高 DPI 显示器，可以用 `SetPixelRatioForTesting()` 稳定验证。

## 做了哪些简化

Stage 93 暂时不实现：

```text
真实 Win32 DPI API 查询
运行时 DPI 改变事件
多显示器 DPI 切换
鼠标坐标从逻辑单位到像素单位的完整转换
```

当前只实现：

```text
保存逻辑窗口尺寸
保存测试用像素比例
计算 framebuffer 尺寸
用 framebuffer 像素计算 renderer viewport
非法像素比例回退为 1x
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage93.cpp
```

再看源码：

```text
MiniVTK/vtkRenderWindow.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
MiniVTK/vtkRenderer.h
```

这一阶段的重点是理解：窗口大小、显示坐标和 OpenGL viewport 并不总是同一个单位。高 DPI 场景下，必须明确哪一步使用逻辑单位，哪一步使用 framebuffer 像素。
