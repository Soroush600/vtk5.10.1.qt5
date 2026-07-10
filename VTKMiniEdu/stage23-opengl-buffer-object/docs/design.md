# Stage 23 设计说明：OpenGL Buffer Object

## 目标

Stage 23 引入一个教学版 OpenGL buffer 封装：

```text
vtkOpenGLBufferObject
```

并让 `vtkOpenGLPolyDataMapper` 能把 `vtkPolyData` 的三角形顶点展开后上传到顶点 buffer。

## 为什么需要这个阶段

前面阶段仍然用固定管线 immediate mode 绘制：

```text
glBegin(GL_TRIANGLES)
glVertex
glEnd()
```

真实 VTK 的 OpenGL 后端不会每次这样逐点提交，而是会把顶点数据整理成 GPU buffer，再由 OpenGL 使用这些 buffer 绘制。

Stage 23 先不要求真实 OpenGL context，也不急着调用 `glBufferData`。它先把“buffer object 的职责”提炼出来：

```text
保存一段连续顶点数据
记录 tuple/component 数量
判断数据是否真的变化
避免重复上传
```

## 主要设计

### `vtkOpenGLBufferObject`

新增文件：

```text
MiniVTK/vtkOpenGLBufferObject.h
```

它提供：

```text
Upload(values, numberOfTuples, numberOfComponents)
Release()
GetNumberOfTuples()
GetNumberOfComponents()
GetUploadCount()
GetValue(index)
```

当前 `Upload()` 做的是 CPU 侧缓存：

```text
把传入数组复制到内部 vector
如果数据、tuple 数和 component 数都没变，则跳过重复上传
如果数据变化，则更新缓存并增加 UploadCount
```

`UploadCount` 是教学辅助，用来在测试中观察是否发生了“重新上传”。

### `vtkOpenGLPolyDataMapper::BuildBufferObjects()`

`vtkOpenGLPolyDataMapper` 新增：

```text
BuildBufferObjects()
GetVertexBuffer()
```

`BuildBufferObjects()` 会：

```text
Update 输入数据
遍历 PolyData 中的三角形
按三角形顺序展开顶点坐标
上传到 VertexBuffer
```

当前上传的是展开后的三角形顶点，而不是索引 buffer。这样源码更短，也更容易看懂。

## 这样设计的好处

- 把“几何数据上传到 GPU 资源”这个概念提前独立出来。
- 为下一阶段 VAO 和后续 shader mapper 做准备。
- 可以在没有 OpenGL context 的测试里验证 buffer 缓存逻辑。
- Mapper 仍然保留旧的 immediate mode 绘制路径，避免一次变化太大。
- 读者可以清楚看到 PolyData 点数据如何被整理成连续顶点数组。

## 做了哪些简化

Stage 23 暂时不实现：

```text
真实 glGenBuffers
真实 glBindBuffer
真实 glBufferData
索引 buffer
normal buffer
color buffer
GPU buffer id 生命周期
多 context 资源管理
```

当前只实现：

```text
CPU 侧 buffer 数据缓存
重复数据跳过上传
PolyData 三角形顶点展开
Mapper 持有 VertexBuffer
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage23.cpp
```

它验证：

```text
buffer 能保存 tuple/component 数量
重复上传相同数据不会增加 UploadCount
数据改变后会重新上传
mapper 能从 PolyData 构建 vertex buffer
mapper 重复构建同样数据不会重复上传
```

再看源码：

```text
MiniVTK/vtkOpenGLBufferObject.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkPolyData.h
```

最重要的调用链是：

```text
mapper.BuildBufferObjects()
  -> mapper.Update()
  -> 遍历 polydata triangles
  -> 展开 point 坐标
  -> VertexBuffer.Upload(...)
```
