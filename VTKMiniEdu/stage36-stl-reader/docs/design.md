# Stage 36 设计说明：STL Reader

## 目标

Stage 36 引入一个极简 ASCII STL reader：

```text
vtkSTLReader
```

它读取 STL 中的三角面片，并输出 `vtkPolyData`。

## 为什么需要这个阶段

Stage 35 的 `vtkPolyDataReader` 使用的是教学自定义格式，适合理解 reader 和 pipeline 的关系。但真实建模和 3D 打印领域常见的三角网格格式之一是 STL。

STL 的核心数据非常贴近当前 MiniVTK：

```text
facet normal ...
outer loop
vertex x y z
vertex x y z
vertex x y z
endloop
endfacet
```

一个 facet 正好对应一个三角形，所以它很适合作为第一个真实格式 reader。

## 主要设计

### `vtkSTLReader`

新增文件：

```text
MiniVTK/vtkSTLReader.h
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

和 `vtkPolyDataReader` 一样，`SetFileName()` 会调用 `Modified()`。

### ASCII STL 解析方式

Stage 36 使用逐词扫描：

```text
遇到 vertex
  读取 x y z
  添加一个点
每收集 3 个 vertex
  添加一个三角形
```

当前不合并重复点。也就是说，两个 facet 即使共享同一个几何坐标，也会生成各自的点。

## 这样设计的好处

- 代码很短，能清楚看到 STL 如何变成 `vtkPolyData`。
- 每个 facet 直接变成一个三角形，映射关系简单。
- Reader 仍然是 pipeline source，后续 mapper/filter 不需要知道数据来自 STL。
- 不合并重复点能避免一开始引入哈希、容差和拓扑合并逻辑。
- 后续如果需要优化，可以单独增加“点合并”阶段。

## 做了哪些简化

Stage 36 暂时不实现：

```text
binary STL
重复点合并
facet normal 保存
STL attribute byte count
错误恢复
大小写兼容
科学计数法特殊处理之外的复杂解析
```

当前只实现：

```text
ASCII STL
vertex 坐标读取
每 3 个 vertex 生成一个 triangle
文件名变化触发 Modified
Update 缓存避免重复读取
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage36.cpp
Tests/sample_ascii.stl
```

它验证：

```text
两个 facet 生成两个三角形
每个 facet 生成三个点
三角形索引按读取顺序生成
最后一个 vertex 坐标正确
重复 Update 不重复执行
```

再看源码：

```text
MiniVTK/vtkSTLReader.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyData.h
```

最重要的调用链是：

```text
reader.SetFileName()
reader.Update()
  -> vtkPolyDataAlgorithm::Update()
       -> vtkSTLReader::RequestData()
            -> 读 vertex
            -> Output.AddPoint()
            -> Output.AddTriangle()
```
