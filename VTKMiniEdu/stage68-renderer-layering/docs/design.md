# Stage 68 设计说明：Renderer Layering

## 目标

Stage 68 给 renderer 加入 layer 概念，并让 render window 支持多个 renderer：

```text
vtkRenderer::SetLayer()
vtkRenderer::GetLayer()
vtkRenderWindow::AddRenderer()
vtkRenderWindow::GetNumberOfRenderers()
vtkRenderWindow::GetRenderer()
```

渲染时，render window 按 layer 从小到大调用 renderer。

## 为什么需要这个阶段

真实 VTK 中，一个窗口可以包含多个 renderer。它们可以用于：

```text
主 3D 场景
角落方向标
二维标注层
交互 overlay
小视口
```

Layer 是理解这些机制的第一步。低 layer 先画，高 layer 后画。

## 主要设计

`vtkRenderer` 新增：

```text
Layer
LastRenderOrder
SetLayer()
GetLayer()
RenderWithOrder()
GetLastRenderOrder()
```

`vtkWin32OpenGLRenderWindow` 从单 renderer：

```text
vtkRenderer* Renderer
```

改为 renderer 列表：

```text
std::vector<vtkRenderer*> Renderers
```

`Render()` 中会复制 renderer 列表，并按 layer 稳定排序：

```text
layer 0 -> 先渲染
layer 1 -> 后渲染
layer 2 -> 更后渲染
```

## 这样设计的好处

- render window 不再只能持有一个 renderer。
- layer 顺序可以被测试验证，不依赖真实窗口。
- 保留 renderer 插入顺序查询，便于学习对象管理和渲染顺序的区别。
- 为 overlay、orientation marker、多视口做准备。

## 做了哪些简化

Stage 68 暂时不实现：

```text
viewport
透明背景
只清一次 color buffer
overlay depth 策略
renderer collection 类
多 renderer interactor 分发
```

当前只实现：

```text
Renderer layer 值
RenderWindow 多 renderer 列表
按 layer 排序渲染
测试可见的 LastRenderOrder
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage68.cpp
```

再看源码：

```text
MiniVTK/vtkRenderer.h
MiniVTK/vtkRenderWindow.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

这一阶段的重点是理解：renderer 的保存顺序和实际渲染顺序可以不同，layer 决定一帧中的覆盖关系。
