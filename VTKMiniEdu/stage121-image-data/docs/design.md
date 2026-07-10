# Stage 121 设计说明：Image Data

## 目标

Stage 121 新增 `vtkImageData`，开始进入数据集体系深化阶段，用最小源码表达规则体素数据。

这一阶段新增的核心能力是：

```text
vtkImageData 继承 vtkDataSet
保存三维 dimensions
根据 dimensions 计算 point 数量
根据 dimensions 计算 structured cell 数量
按 dimensions 分配标量数组
按 i/j/k 读写单个 scalar value
提供 VTK_IMAGE_DATA 数据对象类型
```

## 为什么这样设计

前 120 个 stage 的数据核心一直是 `vtkPolyData`。它适合表达点、线、面：

```text
points
lines
polygons
triangles
```

但真实 VTK 中还有一类非常重要的数据：规则网格图像数据。医学影像、体数据、二维灰度图、三维标量场都可以从 `vtkImageData` 开始理解。

Stage 121 先不做显示和几何细节，只建立一个规则体素数据容器：

```text
dimensions -> point count -> cell count -> scalar storage
```

## 主要接口

```text
vtkImageData::SetDimensions(x, y, z)
vtkImageData::GetDimension(axis)
vtkImageData::GetNumberOfPoints()
vtkImageData::GetNumberOfCells()
vtkImageData::AllocateScalars()
vtkImageData::AllocateScalars(x, y, z)
vtkImageData::GetNumberOfScalarValues()
vtkImageData::SetScalarValue(i, j, k, value)
vtkImageData::GetScalarValue(i, j, k)
vtkImageData::GetDataObjectType()
```

新增类型常量：

```text
VTK_IMAGE_DATA
```

## 点和 cell 的计算

点数量：

```text
numberOfPoints = dimX * dimY * dimZ
```

cell 数量：

```text
xCells = dimX - 1
yCells = dimY - 1
zCells = dimZ > 1 ? dimZ - 1 : 1
numberOfCells = xCells * yCells * zCells
```

这样二维单切片图像也能有 xy cell。

## 标量索引方式

标量数组按 x 最快变化保存：

```text
index = (k * dimY + j) * dimX + i
```

这让 `SetScalarValue(i, j, k, value)` 和 `GetScalarValue(i, j, k)` 可以直接表达三维规则数据访问。

## 和前一阶段的关系

Stage 120 收束了 OpenGL 后端调试视图。

Stage 121 切换到第二卷的下一条主线：数据集体系深化。

从这里开始，MiniVTK 不再只解释 PolyData 渲染，还会逐步加入：

```text
ImageData
StructuredGrid
RectilinearGrid
UnstructuredGrid
cell locator
point locator
field data
typed arrays
```

## 目前没有做什么

```text
不保存 spacing
不保存 origin
不计算真实 bounds
不支持多个 scalar component
不接入 point data / cell data
不显示 image slice
不做图像颜色映射
```

这些内容会在后续阶段继续拆分：

```text
stage122  image geometry
stage123  image slice mapper
stage124  image color mapping
```

## 测试方法

测试覆盖：

```text
vtkImageData 支持 IsA("vtkImageData")
vtkImageData 继承 vtkDataSet
GetDataObjectType() 返回 VTK_IMAGE_DATA
空 image 没有 points / cells
非法 dimensions 不允许分配 scalars
SetDimensions() 保存 x/y/z
point count 等于 dimensions 乘积
cell count 按结构网格 cell 数计算
AllocateScalars() 按 point count 分配标量
按 i/j/k 写入和读取标量
越界读返回 0
越界写返回 false
改变 dimensions 会清空旧 scalars
stage120 的 OpenGL debug viewer 测试继续保留
```

## 学习价值

这一阶段的重点是理解 VTK 为什么把数据集抽象成 `vtkDataSet`，再派生出不同具体数据类型。

对比：

```text
vtkPolyData   -> 显式保存点和 cell 拓扑
vtkImageData  -> 通过 dimensions 隐式表达规则拓扑
```

这种“显式拓扑”和“隐式规则拓扑”的区别，是后续理解 VTK 数据模型的关键。
