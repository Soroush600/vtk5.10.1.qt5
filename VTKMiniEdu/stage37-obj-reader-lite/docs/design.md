# Stage 37 设计说明：OBJ Reader Lite

## 目标

Stage 37 引入极简 OBJ reader：

```text
vtkOBJReader
```

当前只支持 OBJ 中最基础的：

```text
v x y z
f i j k ...
```

并把 `f` 面片三角化为 `vtkPolyData` 中的三角形。

## 为什么需要这个阶段

Stage 36 已经支持 ASCII STL。STL 的优点是简单，但它基本只表达三角面片。OBJ 更常见于建模软件和轻量模型交换，并且会出现三角形、四边形或更多顶点的多边形面。

这个阶段的核心不是实现完整 OBJ，而是学习：

```text
不同文件格式如何统一输出 vtkPolyData
OBJ 的 1-based 索引如何转换为 0-based 点索引
多边形面如何三角化
Reader 的职责边界在哪里
```

## 主要设计

### `vtkOBJReader`

新增文件：

```text
MiniVTK/vtkOBJReader.h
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

### 行级解析

`RequestData()` 按行读取 OBJ 文件：

```text
v 0 0 0
v 1 0 0
f 1 2 3 4
```

解析规则：

```text
v 行：添加一个点
f 行：读取整数点索引
OBJ 索引从 1 开始，MiniVTK 内部索引从 0 开始
```

### 扇形三角化

对于一个四边形：

```text
f 1 2 3 4
```

会生成：

```text
0, 1, 2
0, 2, 3
```

对于 n 个顶点的面，生成 `n - 2` 个三角形。

## 这样设计的好处

- 保持 reader 源码短小，便于学习。
- 直接展示 OBJ 1-based 索引到 C++ 0-based 索引的转换。
- 让 MiniVTK 开始处理非三角面输入。
- 输出仍然统一为 `vtkPolyData`，后续 mapper/filter 不需要知道来源格式。
- 为之后更完整的 OBJ 解析留下扩展空间。

## 做了哪些简化

Stage 37 暂时不实现：

```text
vt 纹理坐标
vn 法线
f 1/2/3 复合索引
负数索引
material
group/object
smoothing group
多文件 mtl
错误恢复
```

当前只实现：

```text
v 点坐标
纯整数 f 索引
1-based 到 0-based 转换
扇形三角化
文件名变化触发 Modified
Update 缓存避免重复读取
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage37.cpp
Tests/sample.obj
```

它验证：

```text
v 行能生成点
四边形 f 能生成两个三角形
OBJ 1-based 索引能正确转成 0-based 索引
重复 Update 不重复执行
```

再看源码：

```text
MiniVTK/vtkOBJReader.h
MiniVTK/vtkPolyDataAlgorithm.h
MiniVTK/vtkPolyData.h
```

最重要的调用链是：

```text
reader.SetFileName()
reader.Update()
  -> vtkPolyDataAlgorithm::Update()
       -> vtkOBJReader::RequestData()
            -> ReadLine()
            -> Output.AddPoint()
            -> AddFaceTriangles()
            -> Output.AddTriangle()
```
