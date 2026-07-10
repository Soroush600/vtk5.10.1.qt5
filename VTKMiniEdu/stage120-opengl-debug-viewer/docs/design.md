# Stage 120 设计说明：OpenGL Debug Viewer

## 目标

Stage 120 新增 `vtkOpenGLDebugViewer`，把当前 frame 相关的 OpenGL 后端状态整理成一份可读的中文调试报告。

这一阶段新增的核心能力是：

```text
读取 mapper 当前 shader 状态
读取 mapper 当前 buffer tuple 数
读取 VAO 是否绑定
读取 mapper texture 是否存在
读取 render pass 分类数量
读取 GPU resource manager 追踪资源数量
生成中文 frame report
保存最近一次报告
统计报告生成次数
```

## 为什么这样设计

Stage 101 到 Stage 119 已经把 OpenGL 后端拆成很多小对象：

```text
mapper
VBO
VAO
shader
texture
FBO
render pass
resource manager
backend summary
```

学习源码时，仅知道这些对象存在还不够。还需要能回答：

```text
这一帧 shader 是否已经 linked？
当前 mapper 有多少 vertex buffer tuple？
VAO 是否绑定？
当前 pass 分类里有几个 pass？
资源管理器追踪了多少对象？
```

Stage 120 用 `vtkOpenGLDebugViewer` 把这些问题收束到一个调试报告中。

## 主要接口

```text
vtkOpenGLDebugViewer::BuildFrameReport(mapper, passes, resources)
vtkOpenGLDebugViewer::GetReportCount()
vtkOpenGLDebugViewer::GetLastReport()
```

`BuildFrameReport()` 不触发真实渲染，只读取对象已有状态。

## 报告内容

当前报告包含：

```text
OpenGL 调试视图
Shader: linked / not-linked
VertexBuffer tuples
NormalBuffer tuples
LineBuffer tuples
PointBuffer tuples
VAO bound
Texture present
MappedVertices
DrawCalls
Passes total / opaque / translucent / overlay
Resources total / buffers / vaos / textures / shaderCaches / fbos
```

这不是 GUI 面板，而是教学版文本调试器。后续如果需要，可以把这个文本显示到窗口、控制台或文件中。

## 和前一阶段的关系

Stage 119 总结对象关系：

```text
哪些对象存在
对象之间如何依赖
```

Stage 120 进一步读取运行状态：

```text
这些对象当前是什么状态
这一帧用了哪些资源
```

两者结合起来：

```text
vtkOpenGLBackendSummary  -> 架构索引
vtkOpenGLDebugViewer     -> 运行状态快照
```

## 目前没有做什么

```text
不创建可视化 GUI 面板
不截图
不显示真实 GPU handle
不访问 OpenGL context
不自动遍历整个 renderer 场景
不把报告写入文件
```

这些内容会在后续应用调试阶段继续扩展：

```text
stage185  render resource report
stage187  scene inspector
stage194  performance counter
stage200  final overview
```

## 测试方法

测试覆盖：

```text
构建 mapper buffer 和 VAO 后生成 debug report
报告包含中文标题
报告包含 shader linked 状态
报告包含 vertex buffer tuple 数
报告包含 VAO bound 状态
报告包含 mapper texture 状态
报告包含 render pass 总数
报告包含 resource manager 总资源数
GetLastReport() 能返回最近一次报告
GetReportCount() 会递增
stage119 的 OpenGL backend summary 测试继续保留
```

## 学习价值

这一阶段把 101-120 的 OpenGL 深化段收束成一个可检查的调试入口。

推荐阅读顺序：

```text
vtkOpenGLDebugViewer.h
vtkOpenGLBackendSummary.h
vtkOpenGLPolyDataMapper.h
vtkGPUResourceManager.h
vtkRenderPassCollection.h
```

如果目标是阅读真实 VTK OpenGL 后端，stage120 可以作为一个检查清单：看到一个 mapper 或 render pass 时，先问它管理了哪些 shader、buffer、texture、state 和 release path。
