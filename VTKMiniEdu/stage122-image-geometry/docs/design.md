# Stage 122 设计说明：Image Geometry

## 目标

Stage 122 在 `vtkImageData` 上加入规则图像几何信息：

```text
dimensions
origin
spacing
bounds
```

这一阶段新增的核心能力是：

```text
保存 origin
保存 spacing
根据 i/j/k 计算点坐标
根据 dimensions、origin、spacing 计算 bounds
非法 spacing 自动回退为 1.0
保留 stage121 的标量存储和 i/j/k 标量访问
```

## 为什么这样设计

Stage 121 的 `vtkImageData` 只表达了规则数据的拓扑：

```text
dimensions -> points -> cells -> scalar values
```

但图像数据还需要回答一个问题：

```text
第 i/j/k 个点在世界坐标中在哪里？
```

真实 VTK 用 `origin` 和 `spacing` 把规则索引空间映射到物理空间。Stage 122 提炼这个最小关系：

```text
point(i,j,k) = origin + (i,j,k) * spacing
```

## 主要接口

```text
vtkImageData::SetOrigin(x, y, z)
vtkImageData::GetOrigin()
vtkImageData::SetSpacing(x, y, z)
vtkImageData::GetSpacing()
vtkImageData::GetPoint(i, j, k)
vtkImageData::GetBounds()
```

`GetBounds()` 返回 `vtkBoundingBox`。

## 隐式几何

`vtkImageData` 不保存每个点的坐标数组。

它只保存：

```text
Dimensions[3]
Origin
Spacing
```

点坐标按需计算：

```text
x = origin.x + i * spacing.x
y = origin.y + j * spacing.y
z = origin.z + k * spacing.z
```

这和 `vtkPolyData` 不同：

```text
vtkPolyData   显式保存 points
vtkImageData  隐式计算 points
```

## bounds 计算

规则图像的 bounds 由第一个点和最后一个点决定：

```text
min = point(0, 0, 0)
max = point(dimX - 1, dimY - 1, dimZ - 1)
```

当前阶段只支持正 spacing。非法 spacing 会回退到 1.0，避免 bounds 方向反转。

## 和前一阶段的关系

Stage 121 建立了：

```text
ImageData dimensions
scalar storage
i/j/k scalar access
```

Stage 122 在此基础上加入：

```text
origin
spacing
point coordinate
bounds
```

这样 `vtkImageData` 开始成为真正的 `vtkDataSet`，而不仅是一个三维数组容器。

## 目前没有做什么

```text
不支持负 spacing
不支持 direction matrix
不支持 extent / whole extent
不支持多 component scalars
不把 scalars 接入 vtkPointData
不显示 image slice
```

这些内容会继续拆到后续阶段。

## 测试方法

测试覆盖：

```text
origin x/y/z 可以保存
spacing x/y/z 可以保存
GetPoint(i,j,k) 使用 origin + index * spacing
GetBounds() 对非空 image 有效
bounds min 等于 origin
bounds max 等于最后一个点坐标
非法 spacing 分量回退为 1.0
stage121 的 ImageData dimensions/scalar 测试继续保留
```

## 学习价值

这一阶段的重点是理解规则数据集为什么不需要显式点坐标。

对于 VTK 源码阅读，这个区别非常重要：

```text
PolyData mapper 需要遍历 points
ImageData mapper 可以根据 index、origin、spacing 计算坐标
```

后续加入 image slice mapper 时，这个几何映射会成为显示切片的基础。
