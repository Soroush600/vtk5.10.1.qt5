# Stage 94 设计说明：Render Timer

## 目标

Stage 94 加入轻量 `vtkRenderTimer`，记录三个关键路径的最近一次耗时和调用次数：

```text
RenderWindow::Render()      整帧渲染
vtkPolyDataAlgorithm::UpdateInternal()  pipeline update
vtkOpenGLPolyDataMapper::BuildBufferObjects()  mapper buffer upload
```

这个阶段的目标不是做完整 profiler，而是给学习者一个最小入口，观察“时间花在渲染、管线更新还是 GPU 资源准备”。

## 为什么需要这个阶段

前面的阶段已经有：

```text
ModifiedTime
GPU resource cache
pipeline debug trace
render pass
reader / mapper / actor / renderer
```

但 debug trace 只能说明发生了什么，不能说明每一步大概花了多久。Stage 94 补上最小计时点，让后续调试时可以区分：

```text
一帧 render 是否被调用
pipeline 是否真的执行
mapper 是否重新上传 buffer
```

## 主要设计

`vtkRenderTimer` 保存三组数据：

```text
LastFrameMilliseconds
LastPipelineUpdateMilliseconds
LastMapperUploadMilliseconds

FrameCount
PipelineUpdateCount
MapperUploadCount
```

每组都有 `Start...()` 和 `End...()` 方法，例如：

```text
StartFrame()
EndFrame()
```

三个挂接点分别是：

```text
vtkWin32OpenGLRenderWindow 持有 Timer，Render() 前后记录 frame
vtkPolyDataAlgorithm 持有 Timer，UpdateInternal() 前后记录 pipeline update
vtkOpenGLPolyDataMapper 持有 Timer，BuildBufferObjects() 前后记录 mapper upload
```

## 这样设计的好处

- 每个对象只记录自己的局部耗时，不需要全局 profiler。
- 测试可以直接验证计数，不依赖真实窗口或 GPU。
- 与 Stage 89 的 debug trace 互补：trace 看流程，timer 看耗时。
- 源码足够短，便于理解计时点应该放在抽象边界上。

## 做了哪些简化

Stage 94 暂时不实现：

```text
平均值 / 最大值 / 最小值
嵌套调用树
跨对象统一 timeline
线程安全
日志自动输出
图形化性能面板
```

当前只实现：

```text
最近一次耗时
累计调用次数
整帧 render 计时
pipeline update 计时
mapper buffer upload 计时
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage94.cpp
```

再看源码：

```text
MiniVTK/vtkRenderTimer.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

这一阶段的重点是理解：性能诊断不应该只看一帧总时间。VTK 这类系统通常要把窗口绘制、管线执行和 GPU 资源准备拆开观察。
