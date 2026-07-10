# Stage 35 设计说明：PolyData Reader

## 目标

Stage 35 引入第一个文件 reader：

```text
vtkPolyDataReader
```

它读取一个极简教学文本格式，并输出 `vtkPolyData`。

## 为什么需要这个阶段

前面阶段的数据主要来自 `vtkSphereSource` 这类程序生成 source。真实 VTK 程序中，数据也经常来自文件：

```text
模型文件
仿真结果
医学影像转换后的网格
调试时保存的中间数据
```

Reader 的关键地位在于：它也是 pipeline 的源头。只要 reader 输出 `vtkPolyData`，后面的 filter、mapper、actor、renderer 都不需要关心数据是程序生成的还是从文件读来的。

## 教学文件格式

Stage 35 使用自定义极简格式：

```text
POINTS 4
0 0 0
1 0 0
0 1 0
0 0 1
TRIANGLES 2
0 1 2
0 2 3
```

含义是：

```text
POINTS n 后面跟 n 行点坐标
TRIANGLES n 后面跟 n 行三角形点索引
```

这个格式不是完整 VTK legacy 格式，只是为了让 reader 概念足够清楚。

## 主要设计

### `vtkPolyDataReader`

新增文件：

```text
MiniVTK/vtkPolyDataReader.h
```

它继承：

```text
vtkPolyDataAlgorithm
```

提供：

```text
SetFileName()
GetFileName()
GetOutput()
GetOutputPort()
Update()
```

`SetFileName()` 会调用 `Modified()`，所以文件名变化会触发下一次 `Update()` 重新读取。

### `RequestData()`

`RequestData()` 的流程是：

```text
清空 Output
打开 FileName
读取 POINTS 段
读取 TRIANGLES 段
把数据写入 Output
```

这样 reader 和 `vtkSphereSource` 一样，都通过 `vtkPolyDataAlgorithm` 输出数据。

## 这样设计的好处

- 文件读取进入 pipeline，而不是绕过 pipeline。
- Mapper 可以直接使用 `reader.GetOutputPort()`。
- 教学格式足够短，便于理解 reader 如何填充 `vtkPolyData`。
- Stage 38 的 writer 可以复用同一格式，形成读写闭环。
- 保留 `ModifiedTime` 缓存机制，展示 reader 与 pipeline 的关系。

## 做了哪些简化

Stage 35 暂时不实现：

```text
完整 VTK legacy 格式
二进制格式
属性数组读取
错误对象和错误码
复杂注释语法
多种 cell 类型
大文件流式读取
```

当前只实现：

```text
POINTS
TRIANGLES
ASCII 文本读取
文件名变化触发 Modified
Update 缓存避免重复读取
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage35.cpp
Tests/sample.poly
```

它验证：

```text
reader 能读取点数
reader 能读取三角形数
点坐标正确
三角形索引正确
同一个文件名下重复 Update 不会重复执行
```

再看源码：

```text
MiniVTK/vtkPolyDataReader.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyData.h
```

最重要的调用链是：

```text
reader.SetFileName()
reader.Update()
  -> vtkPolyDataAlgorithm::Update()
       -> vtkPolyDataReader::RequestData()
            -> Output.AddPoint()
            -> Output.AddTriangle()
mapper.SetInputConnection(reader.GetOutputPort())
```
