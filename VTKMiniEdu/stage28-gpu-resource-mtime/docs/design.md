# Stage 28 设计说明：GPU Resource MTime

## 目标

Stage 28 给 GPU 资源构建加入最小 ModifiedTime 判断：

```text
vtkPolyData::GetMTime()
vtkOpenGLPolyDataMapper::GetBufferBuildTime()
```

目标是避免 mapper 每次渲染都无条件重建 buffer。

## 为什么需要这个阶段

Stage 23 到 Stage 27 已经有：

```text
VertexBuffer
NormalBuffer
VAO
ShaderProgram
```

但如果每次 `Render()` 都重新整理并上传顶点数据，就没有体现 VTK 管线中 MTime 的价值。真实 VTK 会根据数据对象和 mapper 缓存的时间戳判断：

```text
输入数据有没有变？
GPU 资源是否过期？
是否需要重新上传？
```

Stage 28 做一个很小的版本，把这个机制放到 mapper 的 buffer 构建流程里。

## 主要设计

### `vtkPolyData` 支持 MTime

`vtkPolyData` 新增：

```text
Modified()
GetMTime()
```

以下操作会调用 `Modified()`：

```text
Clear()
AddPoint()
AddTriangle()
AddPointNormal()
ClearPointNormals()
```

这样 mapper 可以知道数据是否发生过变化。

### Mapper 缓存输入时间

`vtkOpenGLPolyDataMapper` 新增：

```text
BufferBuildTime
LastInputBuildMTime
GetBufferBuildTime()
```

判断逻辑是：

```text
如果 LastInputBuildMTime == Input.GetMTime()
  输入没有变化，跳过 BuildBufferObjects
否则
  重新展开顶点/法线
  上传 buffer
  更新 BufferBuildTime
  记录 LastInputBuildMTime
```

这里特意把 `BufferBuildTime` 和 `LastInputBuildMTime` 分开。前者表示资源何时构建，后者表示资源对应哪一个输入版本。

## 这样设计的好处

- 展示 MTime 如何保护 GPU 资源缓存。
- 避免未修改输入时重复整理顶点和法线。
- 保留 `vtkOpenGLBufferObject` 自己的数据去重逻辑，形成双层缓存。
- 为后续更复杂的 shader/VAO/VBO 资源管理做准备。
- 让 Stage 10 的 ModifiedTime 概念和现代 OpenGL 后端重新连接起来。

## 做了哪些简化

Stage 28 暂时不实现：

```text
mapper 自身 MTime
property MTime
shader MTime
多输入依赖图
完整 executive 更新时间传播
真实 GPU buffer id 的生命周期判断
```

当前只实现：

```text
PolyData MTime
mapper buffer build time
输入未变化时跳过 buffer 重建
输入变化后重建 vertex/normal buffer
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage28.cpp
```

它验证：

```text
PolyData 修改会增加 MTime
第一次 BuildBufferObjects 会上传数据
输入不变时不会重复上传
输入变化后会重新构建和上传
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkOpenGLBufferObject.h
```

最重要的调用链是：

```text
mesh.AddPoint/AddTriangle()
  -> mesh.Modified()
  -> mesh.GetMTime() 增加

mapper.BuildBufferObjects()
  -> 比较 LastInputBuildMTime 和 Input.GetMTime()
  -> 必要时重建 VertexBuffer/NormalBuffer
  -> 更新 BufferBuildTime
```
