# Stage 1 设计说明：静态 OpenGL 渲染

## 目标

Stage 1 是一个非常小的 VTK 风格渲染链路：

```text
vtkSphereSource
  -> vtkPolyData
  -> vtkPolyDataMapper
  -> vtkActor
  -> vtkRenderer
  -> vtkWin32OpenGLRenderWindow
  -> OpenGL
```

它只做一件事：创建一个原生 Win32 OpenGL 窗口，并显示一个程序生成的球体。

这一阶段不包含：

```text
鼠标交互
文件读取
Qt
对象工厂
脚本语言包装
纹理
文字渲染
跨平台窗口抽象
```

这样做的目的，是让渲染调用链短到可以从 `main.cpp` 一路读到 OpenGL 调用。

## 为什么这样设计

真正的 VTK 要支持很多数据类型、平台、渲染后端、语言绑定、文件格式和扩展机制，所以源码层次很多。生产环境需要这些能力，但学习 OpenGL 封装时，它们会遮住核心路径。

Stage 1 只保留理解 VTK 渲染思想必需的几个概念：

- Source 负责生成数据。
- Data object 负责保存几何数据。
- Mapper 负责把几何数据转换成 OpenGL 绘制调用。
- Actor 表示一个可渲染对象，并持有 Mapper。
- Renderer 管理场景里的 Actor。
- RenderWindow 管理原生窗口和 OpenGL 上下文。

这里故意不追求通用性。例如：

- `vtkPolyData` 只保存点和三角形。
- `vtkPolyDataMapper` 直接使用 OpenGL immediate mode。
- `vtkWin32OpenGLRenderWindow` 只支持 Win32/WGL。

## 主要类

### `vtkSphereSource`

负责生成一个三角网格球体。它保留了 VTK 常见的 source 用法：

```text
设置参数
Update()
GetOutput()
```

这样可以看到“算法对象生成数据对象”的思想，但不实现完整 VTK pipeline。

### `vtkPolyData`

保存最小几何数据：

```text
points:    vtkVec3[]
triangles: int[3][]
```

真实 VTK 的 `vtkPolyData` 支持点、线、多边形、属性数组、法线、纹理坐标等。这里为了学习渲染链路，只保留 Mapper 绘制球体所需的数据。

### `vtkPolyDataMapper`

这是 Stage 1 最关键的类。它把 `vtkPolyData` 转换成 OpenGL 调用：

```text
遍历每个三角形
  遍历三角形的三个顶点
    计算法线
    调用 glNormal
    调用 glVertex
```

它体现了 VTK 里 Mapper 的核心职责：连接“VTK 数据结构”和“底层图形 API”。

### `vtkActor`

持有一个 Mapper，并在渲染时调用 Mapper。

真实 VTK 的 Actor 还会包含变换、材质、纹理、可见性等状态。这里先只保留最关键的关系：

```text
Actor -> Mapper -> PolyData
```

### `vtkRenderer`

保存 Actor 列表，并逐个调用 Actor 的 `Render()`。

真实 VTK 的 Renderer 还负责相机、灯光、裁剪、层、可见性判断等。Stage 1 暂时去掉这些能力，只保留“场景容器”的角色。

### `vtkWin32OpenGLRenderWindow`

负责平台相关的窗口和 OpenGL 上下文管理：

- 创建 Win32 窗口
- 选择 pixel format
- 创建 WGL OpenGL context
- 设置投影矩阵和模型视图矩阵
- 清除颜色和深度缓冲
- 调用 `vtkRenderer::Render()`
- 交换前后缓冲

这个类把“VTK 风格渲染对象”和“原生 OpenGL 上下文管理”的边界显式暴露出来。

## 这样设计的好处

- 源码量很小，可以人工顺着读完。
- 每个类只有一个清晰职责。
- OpenGL 的入口集中在 `vtkPolyDataMapper` 和 `vtkWin32OpenGLRenderWindow`。
- 平台相关代码被限制在 RenderWindow 里。
- 类名和调用方向接近 VTK，后续容易对照 VTK 5.10.1 源码。
- 没有交互逻辑干扰，可以先专注理解渲染链路。

## 使用的方法

- **简化 pipeline**：保留 `Update()` / `GetOutput()`，去掉完整执行管线。
- **保留类职责**：保留 VTK 风格的 Source、Data、Mapper、Actor、Renderer、RenderWindow 分工。
- **单一后端**：只支持 Win32 + WGL + OpenGL。
- **单一数据模型**：只支持三角形 `vtkPolyData`。
- **头文件实现**：方便在 IDE 里直接跳转阅读。
- **Immediate-mode OpenGL**：使用 `glBegin/glVertex/glEnd`，让绘制路径足够直观。

## 推荐阅读顺序

先看：

```text
Demo/main.cpp
```

再看：

```text
vtkSphereSource.h
vtkPolyData.h
vtkPolyDataMapper.h
vtkActor.h
vtkRenderer.h
vtkWin32OpenGLRenderWindow.h
```

最重要的调用链是：

```text
vtkWin32OpenGLRenderWindow::Render()
  -> vtkRenderer::Render()
  -> vtkActor::Render()
  -> vtkPolyDataMapper::Render()
  -> glVertex/glNormal
```

