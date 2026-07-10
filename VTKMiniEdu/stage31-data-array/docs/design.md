# Stage 31 设计说明：Data Array

## 目标

Stage 31 引入最小版数组系统：

```text
vtkDataArray
vtkFloatArray
```

这个阶段暂时不把数组接入 `vtkPolyData`，只先把“带分量的数值数组”这个概念独立提炼出来。

## 为什么需要这个阶段

前面的 `vtkPolyData` 已经有点坐标、三角形和法线，但这些数据大多还是用专门容器直接保存。真实 VTK 中，很多数据都会以数组形式存在：

```text
点坐标
点法线
单元法线
标量
颜色
纹理坐标
```

这些数组通常不是简单的一维列表，而是由多个 tuple 组成；每个 tuple 又有若干 component。例如：

```text
一个三维点坐标 tuple 有 3 个 component：x, y, z
一个 RGB 颜色 tuple 有 3 个 component：r, g, b
一个温度标量 tuple 有 1 个 component：temperature
```

Stage 31 的目的就是先把 tuple/component 模型讲清楚，为后续 `vtkPointData`、`vtkCellData`、标量着色和文件读写做准备。

## 主要设计

### `vtkDataArray`

新增文件：

```text
MiniVTK/vtkDataArray.h
```

它是数组抽象基类，保存：

```text
Name
NumberOfComponents
```

并提供抽象接口：

```text
GetNumberOfTuples()
GetComponent(tuple, component)
SetComponent(tuple, component, value)
```

这里保留 VTK 风格命名，但实现只服务教学用途。

### `vtkFloatArray`

新增文件：

```text
MiniVTK/vtkFloatArray.h
```

它继承 `vtkDataArray`，内部用：

```text
std::vector<float>
```

连续保存所有数值。tuple/component 到一维下标的映射规则是：

```text
flatIndex = tupleIndex * NumberOfComponents + componentIndex
```

例如一个 3 分量数组中插入两个 tuple：

```text
(1, 2, 3)
(4, 5, 6)
```

内部存储就是：

```text
1, 2, 3, 4, 5, 6
```

## 这样设计的好处

- 把“属性数组”从具体几何对象中拆出来，方便后续复用。
- tuple/component 模型和真实 VTK 的学习路径一致。
- `vtkFloatArray` 源码很短，适合作为理解 VTK data array 的入口。
- 后续 `vtkPointData`、`vtkCellData` 可以直接持有这些数组。
- 标量映射、颜色数组、法线数组都能沿用同一套访问方式。

## 做了哪些简化

Stage 31 暂时不实现：

```text
vtkDoubleArray
vtkIntArray
vtkUnsignedCharArray
vtkAbstractArray
运行时类型系统
数组范围自动计算
数组深拷贝/浅拷贝
越界检查和错误对象
引用计数对象基类接入
```

当前只实现：

```text
数组名称
分量数量
插入单分量 value
插入三分量 tuple
读取和修改 tuple component
根据 value 数量计算 tuple 数量
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage31.cpp
```

它验证：

```text
数组名称可以保存
component 数量可以保存
tuple 数量按 value 数量和 component 数量计算
三分量 tuple 可以按 tuple/component 读取
SetComponent 可以修改指定分量
单分量数组可以用 InsertNextValue/GetValue 访问
```

再看源码：

```text
MiniVTK/vtkDataArray.h
MiniVTK/vtkFloatArray.h
```

最重要的概念是：

```text
vtkDataArray 负责定义数组语义
vtkFloatArray 负责保存 float 数据
tuple/component 访问会被转换成连续内存下标
```
