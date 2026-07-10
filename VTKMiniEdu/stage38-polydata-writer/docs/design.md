# Stage 38 设计说明：PolyData Writer

## 目标

Stage 38 引入第一个 writer：

```text
vtkPolyDataWriter
```

它把 `vtkPolyData` 写回 Stage 35 使用的极简教学文本格式。

## 为什么需要这个阶段

Reader 解决的是“文件如何进入 VTK 数据对象”。Writer 解决的是反方向：

```text
内存里的 vtkPolyData 如何保存成文件
中间处理结果如何落盘
调试时如何检查 pipeline 某一步的输出
```

Stage 35 已经定义了一个很短的教学格式。Stage 38 复用这个格式，让 reader 和 writer 形成闭环。

## 输出格式

Writer 输出：

```text
POINTS n
x y z
...
TRIANGLES m
a b c
...
```

这和 `vtkPolyDataReader` 的输入格式一致，所以写出的文件可以直接读回。

## 主要设计

### `vtkPolyDataWriter`

新增文件：

```text
MiniVTK/vtkPolyDataWriter.h
```

提供：

```text
SetFileName()
GetFileName()
SetInputData()
GetInput()
Write()
GetWriteCount()
```

当前 writer 是一个简单 sink 对象，不继承 `vtkPolyDataAlgorithm`。这样能先把“序列化”本身讲清楚。

### `Write()`

写出流程：

```text
检查 Input 和 FileName
打开输出文件
写 POINTS 段
写 TRIANGLES 段
记录 WriteCount
```

## 这样设计的好处

- 和 Stage 35 的 reader 形成读写闭环。
- 源码很短，重点集中在 `vtkPolyData` 的序列化。
- 测试可以通过“写出再读回”验证格式兼容。
- 后续可以逐步扩展属性数组、法线、标量等内容。

## 做了哪些简化

Stage 38 暂时不实现：

```text
完整 VTK legacy writer
二进制 writer
属性数组写出
错误码
pipeline sink executive
压缩
浮点精度格式控制
```

当前只实现：

```text
点坐标写出
三角形索引写出
WriteCount 记录
和 vtkPolyDataReader 的格式兼容
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage38.cpp
```

它验证：

```text
构造 vtkPolyData
用 vtkPolyDataWriter 写出文件
用 vtkPolyDataReader 读回文件
点数、三角形数、坐标和索引保持一致
```

再看源码：

```text
MiniVTK/vtkPolyDataWriter.h
MiniVTK/vtkPolyDataReader.h
MiniVTK/vtkPolyData.h
```

最重要的调用链是：

```text
writer.SetInputData(polyData)
writer.SetFileName(path)
writer.Write()
  -> 写 POINTS
  -> 写 TRIANGLES
reader.SetFileName(path)
reader.Update()
  -> 读回 vtkPolyData
```
