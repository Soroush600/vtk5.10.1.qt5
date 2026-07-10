# Stage 8 设计说明：PolyData Normals

## 目标

Stage 8 在 Stage 7 的光照基础上，引入显式法线计算：

```text
vtkPolyDataNormals
```

Stage 7 中，`vtkPolyDataMapper` 直接用点坐标归一化作为法线：

```text
normal = normalize(point)
```

这种写法只对以原点为中心的球体近似成立。Stage 8 把法线变成 `vtkPolyData` 的数据属性，并由一个 filter 负责计算。

新的链路是：

```text
vtkSphereSource
  -> vtkPolyData
  -> vtkPolyDataNormals
  -> 带 point normals 的 vtkPolyData
  -> vtkPolyDataMapper
```

## 为什么 VTK 需要这个概念

光照计算依赖法线。法线不是 OpenGL 窗口状态，也不是 Actor 外观状态，而是几何数据的属性。

真实 VTK 中，很多几何属性都附着在数据对象上，例如：

```text
点坐标
单元
点法线
单元法线
标量
向量
纹理坐标
```

Mapper 应该读取这些属性并提交给图形 API，而不是自己临时猜测。

Stage 8 体现的分工是：

```text
vtkPolyData        ：保存几何和点法线
vtkPolyDataNormals ：根据三角形计算点法线
vtkPolyDataMapper  ：读取点法线并调用 glNormal
```

## 主要变化

### `vtkPolyData`

新增点法线存储：

```text
std::vector<vtkVec3> PointNormals
```

新增接口：

```text
AddPointNormal()
ClearPointNormals()
GetNumberOfPointNormals()
GetPointNormal()
```

### `vtkPolyDataNormals`

新增一个极简 filter：

```text
SetInputData()
Update()
GetOutput()
```

`Update()` 做的事情：

```text
复制输入点
复制输入三角形
遍历每个三角形
用叉乘计算面法线
把面法线累加到三个顶点
最后归一化每个点法线
```

### `vtkPolyDataMapper`

Mapper 渲染时优先使用 `vtkPolyData` 中已有的点法线：

```text
if point normals count == point count
  normal = polyData.GetPointNormal(pointId)
else
  normal = normalize(point)
```

保留 fallback 是为了让没有经过 normals filter 的旧数据仍然能显示。

## 这样设计的好处

- 法线从 Mapper 中拆出来，职责更清楚。
- Mapper 更接近真实 VTK：读取数据属性，而不是临时生成属性。
- 为后续 `PointData / CellData / vtkFloatArray` 打基础。
- 光照结果不再依赖“点坐标刚好像法线”这种特殊情况。
- 引入了第一个明确的 filter，为后续 pipeline 阶段做铺垫。

## 做了哪些简化

Stage 8 暂时不实现：

```text
vtkPointData
vtkCellData
vtkFloatArray
单元法线
feature angle
split normals
一致法线方向修复
非三角形单元
完整 pipeline 连接
```

当前只支持三角形 polydata，并且只计算点法线。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage08.cpp
```

它用一个 XY 平面三角形验证点法线应该是 `(0, 0, 1)`。

再看：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkPolyDataNormals.h
MiniVTK/vtkPolyDataMapper.h
Demo/main.cpp
```

最重要的调用链是：

```text
Demo/main.cpp
  -> sphere.Update()
  -> normals.SetInputData(sphere.GetOutput())
  -> normals.Update()
  -> mapper.SetInputData(normals.GetOutput())
  -> vtkPolyDataMapper::Render()
  -> polyData.GetPointNormal(...)
  -> glNormal3d(...)
```

