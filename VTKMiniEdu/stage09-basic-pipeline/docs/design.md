# Stage 9 设计说明：Basic Pipeline

## 目标

Stage 9 在 Stage 8 的法线 filter 基础上，引入最小 VTK pipeline 概念：

```text
GetOutputPort()
SetInputConnection()
Update()
```

Stage 8 的连接方式是手动的：

```text
sphere.Update()
normals.SetInputData(sphere.GetOutput())
normals.Update()
mapper.SetInputData(normals.GetOutput())
```

Stage 9 改成连接式：

```text
normals.SetInputConnection(sphere.GetOutputPort())
mapper.SetInputConnection(normals.GetOutputPort())
mapper.Update()
```

Mapper 更新时会沿连接向上游拉取数据。

## 为什么 VTK 需要这个概念

真实 VTK 不是简单函数调用库，而是一个数据流管线系统。

一个典型链路是：

```text
Source -> Filter -> Filter -> Mapper
```

如果每一步都手动 `Update()` 和 `SetInputData()`，应用代码会变得很乱，也无法表达“这个对象连接到那个对象的输出”。

Pipeline 的价值是：

```text
对象之间保存连接关系
下游可以触发上游更新
Filter 不关心输入来自哪个具体 source
Mapper 不关心前面有几个 filter
```

Stage 9 只实现最小版本，帮助理解 VTK pipeline 的核心方向。

## 主要变化

### `vtkAlgorithmOutput`

新增输出端口对象：

```text
vtkAlgorithmOutput
```

它只保存一个 producer：

```text
vtkPolyDataAlgorithm* Producer
```

真实 VTK 的 output port 会携带端口编号、数据对象类型、executive 等信息。这里全部省略。

### `vtkPolyDataAlgorithm`

新增一个极简算法基类：

```text
vtkPolyDataAlgorithm
```

它保存：

```text
vtkPolyData Output
vtkAlgorithmOutput OutputPort
```

提供：

```text
GetOutput()
GetOutputPort()
Update()
```

子类实现：

```text
RequestData()
```

### `vtkSphereSource`

`vtkSphereSource` 继承 `vtkPolyDataAlgorithm`。

原来的 `Update()` 内容移动到：

```text
RequestData()
```

外部仍然可以调用 `Update()`，但现在这个方法来自基类。

### `vtkPolyDataNormals`

`vtkPolyDataNormals` 也继承 `vtkPolyDataAlgorithm`。

它保留旧接口：

```text
SetInputData()
```

同时新增：

```text
SetInputConnection()
```

如果设置了 input connection，`RequestData()` 会先更新上游 producer，再读取上游 output。

### `vtkPolyDataMapper`

Mapper 新增：

```text
SetInputConnection()
Update()
```

`Update()` 会：

```text
找到 input connection 的 producer
调用 producer->Update()
把 producer->GetOutput() 作为自己的输入
```

渲染时也会先调用 `Update()`，确保连接链路有数据。

## 这样设计的好处

- Demo 代码更接近真实 VTK 使用方式。
- Source、filter、mapper 之间形成明确连接。
- Mapper 可以沿 pipeline 拉取更新。
- 后续实现 ModifiedTime 时有了基础结构。
- `vtkPolyDataNormals` 不再必须手动拿 source 的 output。

## 做了哪些简化

Stage 9 暂时不实现：

```text
vtkAlgorithm 完整基类
vtkExecutive
vtkInformation
多个输入端口
多个输出端口
数据类型检查
UpdateExtent
Streaming
ModifiedTime
循环依赖检测
```

当前只支持：

```text
一个 vtkPolyData 输出
一个输入连接
source/filter/mapper 的最小连接
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage09.cpp
```

它展示了新的连接方式：

```text
sphere.GetOutputPort()
normals.SetInputConnection(...)
mapper.SetInputConnection(...)
mapper.Update()
```

再看：

```text
MiniVTK/vtkAlgorithmOutput.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkSphereSource.h
MiniVTK/vtkPolyDataNormals.h
MiniVTK/vtkPolyDataMapper.h
Demo/main.cpp
```

最重要的调用链是：

```text
mapper.Update()
  -> normals.Update()
  -> sphere.Update()
  -> sphere.RequestData()
  -> normals.RequestData()
  -> mapper.GetInput()
```

