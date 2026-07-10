# Stage 13 设计说明：Object Factory Lite

## 目标

Stage 13 在 Stage 12 的智能指针和对象系统基础上，引入一个极简对象工厂思想：

```text
vtkRenderWindow::New()
  -> vtkWin32OpenGLRenderWindow
```

本阶段新增：

```text
vtkRenderWindow
```

并让：

```text
vtkWin32OpenGLRenderWindow
```

继承 `vtkRenderWindow`。

## 为什么 VTK 需要这个概念

应用代码通常希望写：

```text
vtkRenderWindow* window = vtkRenderWindow::New();
```

而不是直接写：

```text
vtkWin32OpenGLRenderWindow* window = vtkWin32OpenGLRenderWindow::New();
```

因为真实 VTK 需要根据平台和构建后端选择具体实现：

```text
Windows  -> vtkWin32OpenGLRenderWindow
X11      -> vtkXOpenGLRenderWindow
macOS    -> vtkCocoaRenderWindow
```

这种设计把“公共接口”和“平台实现”分开。

Stage 13 只实现一个教学版 factory：固定让 `vtkRenderWindow::New()` 返回 `vtkWin32OpenGLRenderWindow`。

## 主要变化

### `vtkRenderWindow`

新增抽象基类：

```text
vtkRenderWindow
```

继承：

```text
vtkObject
```

声明公共接口：

```text
AddRenderer()
SetInteractorStyle()
Create()
Start()
Render()
```

并提供：

```text
static New()
```

### `vtkWin32OpenGLRenderWindow`

现在继承：

```text
vtkRenderWindow
```

并实现所有虚函数。

它仍然负责：

```text
创建 Win32 窗口
创建 WGL OpenGL context
处理 Win32 消息
调用 Renderer 渲染
```

### `IsA()`

Stage 13 加入一个非常简化的类型判断：

```text
IsA("vtkRenderWindow")
IsA("vtkWin32OpenGLRenderWindow")
```

这只是为了帮助测试和学习“基类指针实际指向具体实现类”。它不是完整 VTK RTTI 系统。

## 这样设计的好处

- 应用代码可以依赖 `vtkRenderWindow` 抽象接口。
- 平台细节集中在 `vtkWin32OpenGLRenderWindow`。
- 可以看到 VTK 为什么有大量 `vtkOpenGL*`、`vtkWin32*` 具体实现类。
- 为后续更完整的 object factory 和 backend abstraction 做准备。
- 保持源码短，不引入插件系统。

## 做了哪些简化

Stage 13 暂时不实现：

```text
真正的 vtkObjectFactory
动态注册
插件加载
多个 factory 优先级
跨平台后端选择
vtkTypeMacro
完整运行时类型系统
```

当前 factory 是硬编码的：

```text
vtkRenderWindow::New()
  return vtkWin32OpenGLRenderWindow::New()
```

另外，因为实现是头文件内联的，使用 `vtkRenderWindow::New()` 的编译单元需要包含 `vtkWin32OpenGLRenderWindow.h`，这相当于教学版的“注册实现入口”。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage13.cpp
```

它验证：

```text
vtkRenderWindow::New() 能创建对象
返回对象是 vtkObject
IsA("vtkRenderWindow") 成立
IsA("vtkWin32OpenGLRenderWindow") 成立
可以 dynamic_cast 到具体实现
```

再看：

```text
MiniVTK/vtkRenderWindow.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
MiniVTK/vtkObjectBase.h
MiniVTK/vtkObject.h
Demo/main.cpp
```

最重要的关系是：

```text
vtkObjectBase
  -> vtkObject
  -> vtkRenderWindow
  -> vtkWin32OpenGLRenderWindow
```

以及：

```text
vtkRenderWindow::New()
  -> vtkWin32OpenGLRenderWindow::New()
```

