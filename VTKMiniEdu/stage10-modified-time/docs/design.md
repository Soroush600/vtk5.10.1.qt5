# Stage 10 设计说明：Modified Time

## 目标

Stage 10 在 Stage 9 的 Basic Pipeline 基础上，引入最小版 Modified Time：

```text
Modified()
GetMTime()
GetBuildTime()
GetExecuteCount()
```

Stage 9 中，每次调用：

```text
mapper.Update()
```

都会沿 pipeline 重新执行：

```text
sphere.Update()
normals.Update()
```

Stage 10 的目标是：如果参数没有变化，重复 `Update()` 不重复执行；只有对象自身或上游发生变化时才重新计算。

## 为什么 VTK 需要这个概念

VTK pipeline 可能很长，数据也可能很大。如果每次渲染都无条件重新计算，会浪费大量时间。

Modified Time 的核心思想是：

```text
对象被修改时，更新时间戳
算法执行完成时，记录构建时间戳
下次 Update 时比较时间戳
只有输入或自己比构建时间新，才重新执行
```

真实 VTK 使用 `MTime` 判断很多对象是否变化，例如：

```text
source 参数
filter 输入
mapper 输入
actor property
camera
transform
```

Stage 10 只先把这个思想用于 source/filter pipeline。

## 主要变化

### `vtkPolyDataAlgorithm`

新增状态：

```text
MTime
BuildTime
ExecuteCount
```

新增接口：

```text
Modified()
GetMTime()
GetBuildTime()
GetExecuteCount()
```

`Update()` 的逻辑变成：

```text
inputTime = GetInputMTime()
如果 BuildTime >= MTime 且 BuildTime >= inputTime
  直接返回
否则
  RequestData()
  更新 BuildTime
  ExecuteCount++
```

`ExecuteCount` 不是 VTK 的核心 API，这里用于测试和学习，帮助确认是否真的跳过了重复执行。

### `vtkSphereSource`

参数 setter 会调用 `Modified()`：

```text
SetRadius()
SetThetaResolution()
SetPhiResolution()
```

如果设置的值没有变化，则不修改 MTime。

### `vtkPolyDataNormals`

`SetInputData()` 和 `SetInputConnection()` 会调用 `Modified()`。

Filter 的 `GetInputMTime()` 会查看上游 producer 的：

```text
GetMTime()
GetBuildTime()
```

这样上游参数变化后，filter 能知道自己需要重新执行。

## 这样设计的好处

- 重复 `mapper.Update()` 不再无条件重算 source/filter。
- source 参数变化后，pipeline 能重新计算。
- 为后续更完整的 VTK object / pipeline 机制打基础。
- 通过 `ExecuteCount` 可以直接看到缓存是否生效。
- 仍然保持代码短，适合作为教学阶段。

## 做了哪些简化

Stage 10 暂时不实现：

```text
完整 vtkObject
完整 vtkTimeStamp
线程安全时间戳
多输入依赖
多输出端口
executive
information object
mapper 自身 MTime
actor/property/camera 的 MTime 传播
```

当前只支持：

```text
vtkPolyDataAlgorithm 自身 MTime
一个输入连接的 input MTime
source/filter 是否需要重算
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage10.cpp
```

它验证：

```text
第一次 mapper.Update() 会执行 source/filter
第二次 mapper.Update() 不重复执行
修改 sphere 半径后会重新执行 source/filter
```

再看：

```text
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkSphereSource.h
MiniVTK/vtkPolyDataNormals.h
MiniVTK/vtkPolyDataMapper.h
```

最重要的调用链是：

```text
sphere.SetRadius(...)
  -> sphere.Modified()
mapper.Update()
  -> normals.Update()
  -> normals 发现 inputTime 更新
  -> sphere.Update()
  -> sphere.RequestData()
  -> normals.RequestData()
```

