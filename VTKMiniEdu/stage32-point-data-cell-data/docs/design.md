# Stage 32 设计说明：Point Data / Cell Data

## 目标

Stage 32 在 Stage 31 的数组基础上，引入最小版属性容器：

```text
vtkDataSetAttributes
vtkPointData
vtkCellData
```

并让 `vtkPolyData` 拥有：

```text
GetPointData()
GetCellData()
```

## 为什么需要这个阶段

`vtkDataArray` 只解决了“如何保存带分量的数值数组”。但真实数据对象还需要回答另一个问题：

```text
这个数组属于点，还是属于单元？
```

例如：

```text
每个点一个温度值：point data scalars
每个点一个法线：point data normals
每个三角形一个材料编号：cell data scalars
每个三角形一个面法线：cell data normals
```

所以 VTK 会把几何拓扑和属性数据分开：`vtkPolyData` 保存点和三角形，`vtkPointData` / `vtkCellData` 保存附着在点或单元上的数组。

## 主要设计

### `vtkDataSetAttributes`

新增文件：

```text
MiniVTK/vtkDataSetAttributes.h
```

它是 `vtkPointData` 和 `vtkCellData` 的共同基础，负责保存：

```text
数组列表
Scalars 指针
Normals 指针
按名称查找数组
```

这里没有实现真实 VTK 的完整 attribute 系统，只保留最常用、最容易理解的部分。

### `vtkPointData`

新增文件：

```text
MiniVTK/vtkPointData.h
```

它继承 `vtkDataSetAttributes`，语义上表示“每个点上的属性数组”。

### `vtkCellData`

新增文件：

```text
MiniVTK/vtkCellData.h
```

它继承 `vtkDataSetAttributes`，语义上表示“每个单元上的属性数组”。

### `vtkPolyData`

`vtkPolyData` 新增成员：

```text
vtkPointData PointData
vtkCellData CellData
```

并提供：

```text
GetPointData()
GetCellData()
```

为了让属性变化也能影响管线缓存，`vtkPointData` / `vtkCellData` 设置 scalars 或 normals 时，会通过一个极简回调通知所属 `vtkPolyData::Modified()`。

## 这样设计的好处

- 几何拓扑和属性数组分离，结构更接近真实 VTK。
- 后续标量着色可以从 `GetPointData()->GetScalars()` 读取数据。
- 后续法线系统可以逐步从专用 `PointNormals` 迁移到 `vtkPointData`。
- 文件 reader 可以把读到的属性数组挂到 point data 或 cell data。
- `vtkDataSetAttributes` 避免 `vtkPointData` 和 `vtkCellData` 复制同一套数组管理逻辑。

## 做了哪些简化

Stage 32 暂时不实现：

```text
field data
texture coordinates
global ids
pedigree ids
active attribute 多类型枚举
数组引用计数
深拷贝/浅拷贝
attribute copy flag
真实 VTK 的 vtkInformation 机制
```

当前只实现：

```text
AddArray()
GetArray(name)
SetScalars()/GetScalars()
SetNormals()/GetNormals()
PointData 和 CellData 挂接到 PolyData
属性修改触发 PolyData ModifiedTime 更新
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage32.cpp
```

它验证：

```text
PolyData 能返回 PointData 和 CellData
PointData 可以保存 scalars 和 normals
CellData 可以保存 scalars
数组可以按名称查找
设置属性数组会更新 PolyData 的 MTime
```

再看源码：

```text
MiniVTK/vtkDataSetAttributes.h
MiniVTK/vtkPointData.h
MiniVTK/vtkCellData.h
MiniVTK/vtkPolyData.h
```

最重要的关系是：

```text
vtkPolyData
  -> vtkPointData
       -> vtkDataArray*
  -> vtkCellData
       -> vtkDataArray*
```
