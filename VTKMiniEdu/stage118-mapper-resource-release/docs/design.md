# Stage 118 设计说明：Mapper Resource Release

## 目标

Stage 118 让 `vtkOpenGLPolyDataMapper` 拥有主动释放 GPU 资源的能力，并在输入数据变化时释放旧资源。

这一阶段新增的核心能力是：

```text
vtkOpenGLPolyDataMapper::ReleaseGraphicsResources()
vtkOpenGLPolyDataMapper::GetResourceReleaseCount()
SetInputData() 更换已有输入时释放旧资源
SetInputConnection() 更换已有连接时释放旧资源
释放 VBO / VAO / 映射 id / build time / 最近 draw 统计
```

## 为什么这样设计

Stage 117 已经把 GPU 资源管理提升到 `vtkGPUResourceManager`，但真实渲染中还有一个更贴近 VTK 的问题：

```text
mapper 自己持有的资源，应该由 mapper 自己知道何时失效
```

`vtkOpenGLPolyDataMapper` 内部已经有：

```text
VertexBuffer
NormalBuffer
ColorBuffer
TexCoordBuffer
LineVertexBuffer
PointVertexBuffer
VertexArrayObject
MappedPointIds
MappedCellIds
BufferBuildTime
LastInputBuildMTime
```

当输入数据换成另一个 `vtkPolyData` 时，旧 buffer 和旧 point/cell 映射已经不再可信。Stage 118 让 mapper 在输入变化时主动清空这些资源。

## 主要接口

```text
vtkOpenGLPolyDataMapper::ReleaseGraphicsResources()
vtkOpenGLPolyDataMapper::GetResourceReleaseCount()
```

`ReleaseGraphicsResources()` 当前会清理：

```text
VertexBuffer
NormalBuffer
ColorBuffer
TexCoordBuffer
LineVertexBuffer
PointVertexBuffer
VertexArrayObject
MappedPointIds
MappedCellIds
BufferBuildTime
LastInputBuildMTime
LastDrawVertexCount
LastDrawLineVertexCount
LastDrawPointVertexCount
```

## 输入变化策略

本阶段在 `vtkOpenGLPolyDataMapper` 中隐藏基类的 `SetInputData()` 和 `SetInputConnection()`：

```text
已有 input 且新 input 不同       -> ReleaseGraphicsResources()
已有 connection 且新 connection 不同 -> ReleaseGraphicsResources()
```

第一次设置输入不会计入 release，因为此时没有旧 GPU 资源需要释放。

## 和前一阶段的关系

Stage 117 的重点是统一资源管理器：

```text
manager -> release many resource objects
```

Stage 118 的重点是 mapper 自己的失效判断：

```text
input changed -> mapper releases its old resources
```

两者互补：

```text
窗口销毁 / 全局释放      -> vtkGPUResourceManager
mapper 输入变化 / 局部失效 -> vtkOpenGLPolyDataMapper
```

## 目前没有做什么

```text
不处理真实 OpenGL context 参数
不释放外部传入的 texture 对象
不销毁 shader program 对象
不把 mapper 接入全局 vtkGPUResourceManager
不处理引用计数和多 mapper 共享资源
```

这些内容会在后续阶段继续细分。

## 测试方法

测试覆盖：

```text
mapper 可从三角形 PolyData 构建 vertex buffer
BindVertexArray() 会绑定 VAO
构建后记录 point/cell 映射 id
ReleaseGraphicsResources() 会清空 buffer
ReleaseGraphicsResources() 会解绑 VAO
ReleaseGraphicsResources() 会清空映射 id
ReleaseGraphicsResources() 会清空 build time
显式 release 会增加 release count
更换已有输入会释放旧资源
释放后可以从新输入重新构建 buffer
stage117 的 GPU resource manager 测试继续保留
```

## 学习价值

这一阶段的重点是理解 VTK mapper 为什么不是单纯的“画一下”对象。

mapper 同时承担：

```text
把数据集展开成 GPU buffer
记录输入数据到渲染顶点的映射
缓存 OpenGL 对象
判断缓存何时失效
释放不再可信的资源
```

这正是 VTK OpenGL mapper 源码复杂的原因之一。Stage 118 把其中最核心的生命周期问题拆成一个很小、可测试的版本。
