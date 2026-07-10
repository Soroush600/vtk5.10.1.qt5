# Stage 43 设计说明：Depth Buffer Selection

## 目标

Stage 43 在 `vtkRenderState` 中加入最小的深度缓冲策略字段：

```text
UseDepthBuffer
UseDepthTest
UseDepthPeeling
```

它表达“当前渲染流程希望怎样使用深度信息”，为后续不透明/透明 pass、选择高亮和 overlay 绘制做准备。

## 为什么需要这个阶段

OpenGL 3D 显示离不开 depth buffer。前面阶段的 Win32 OpenGL 窗口已经请求了 24 位深度缓冲，并开启了：

```text
glEnable(GL_DEPTH_TEST)
glClear(GL_DEPTH_BUFFER_BIT)
```

但这些状态都直接写在窗口渲染函数里。随着 render pass 增多，不同 pass 可能需要不同的深度策略：

```text
普通模型：写 depth buffer，并开启 depth test
高亮边框：可能开启 depth test，但不写 depth buffer
overlay 坐标轴：可能关闭 depth test
透明物体：后续可能选择 depth peeling
```

Stage 43 不实现完整透明排序或 depth peeling，只把“策略选择”放进 render state，让后续 stage 有地方继续扩展。

## 主要设计

### `vtkRenderState`

新增接口：

```text
SetUseDepthBuffer(bool)
GetUseDepthBuffer()
SetUseDepthTest(bool)
GetUseDepthTest()
SetUseDepthPeeling(bool)
GetUseDepthPeeling()
```

默认值：

```text
UseDepthBuffer = true
UseDepthTest = true
UseDepthPeeling = false
```

这个默认值对应最普通的 3D 模型渲染：有深度缓冲，做深度测试，但不启用复杂透明策略。

### 窗口层仍然负责真实 OpenGL 状态

`vtkWin32OpenGLRenderWindow` 仍然负责：

```text
PIXELFORMATDESCRIPTOR.cDepthBits = 24
glEnable(GL_DEPTH_TEST)
glClear(GL_DEPTH_BUFFER_BIT)
```

Stage 43 暂时不让 `vtkRenderState` 直接调用 OpenGL。这样可以保持职责清晰：

```text
vtkRenderState：表达选择
OpenGL render window / pass：翻译选择到 OpenGL
```

## 这样设计的好处

- 把 depth 相关策略从窗口硬编码里抽象出来。
- 后续 render pass 可以根据 state 决定是否开启 depth test 或 depth write。
- `UseDepthPeeling` 先作为教学占位，提醒透明渲染不是简单开关。
- 代码量很小，避免在学习阶段过早进入复杂透明算法。

## 做了哪些简化

Stage 43 暂时不实现：

```text
glDepthMask
glDepthFunc
真实 depth peeling
透明物体排序
多层 depth texture
framebuffer object
```

当前只实现：

```text
三个 depth 策略布尔值
默认普通 3D depth 行为
测试验证策略可读写
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage43.cpp
```

它验证：

```text
默认开启 depth buffer
默认开启 depth test
默认关闭 depth peeling
三个策略都可以独立修改
```

再看源码：

```text
MiniVTK/vtkRenderState.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
```

这一阶段的关键是理解：MiniVTK 先把“渲染想要什么”表示出来，下一步才把这些选择翻译成具体 OpenGL 调用。
