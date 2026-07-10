# Stage 73 设计说明：Polygon Cell

## 目标

Stage 73 在 `vtkPolyData` 中加入 polygon cell：

```text
AddPolygon(numberOfIds, ids)
GetPolygons()
GetNumberOfPolygons()
```

polygon 使用 `vtkCellArray` 保存多个 point id，并在 mapper 中被转换为三角形。

## 为什么需要这个阶段

真实 VTK 的 `vtkPolyData` 可以保存多边形面。OpenGL 固定管线虽然可以画 polygon，但现代渲染路径通常更偏向三角形。

因此这个阶段展示一个关键转换：

```text
数据层 polygon cell
        ↓
mapper 扇形三角化
        ↓
OpenGL triangle vertex buffer
```

## 主要设计

`vtkPolyData` 新增：

```text
vtkCellArray PolygonCells
AddPolygon()
GetPolygons()
GetNumberOfPolygons()
```

`vtkOpenGLPolyDataMapper` 在构建三角形 buffer 时追加 polygon 三角化：

```text
p0, p1, p2, p3 -> (p0,p1,p2), (p0,p2,p3)
```

固定管线 `Render()` 也使用同样的扇形三角化方式。

## 这样设计的好处

- 让 `vtkCellArray` 继续承担变长 cell 的统一表示。
- 保持 OpenGL 后端仍只需要处理三角形顶点流。
- 学习者可以看清 mapper 负责把 VTK cell 翻译成 GPU 友好的 primitive。
- 为后续 cell type、cell data 和 id 映射做准备。

## 做了哪些简化

Stage 73 暂时不实现：

```text
凹多边形三角化
带洞 polygon
法线方向修正
polygon 专用拾取
strip
真实 VTK 的 cell array 紧凑布局
```

当前只实现：

```text
凸 polygon
扇形三角化
polygon 生成 triangle vertex buffer
固定管线和 buffer 构建路径同步
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage73.cpp
```

再看源码：

```text
MiniVTK/vtkPolyData.h
MiniVTK/vtkCellArray.h
MiniVTK/vtkOpenGLPolyDataMapper.h
```

这一阶段的重点是理解：polygon 是数据模型中的一个面 cell，但 mapper 会把它拆成三角形后再交给 OpenGL。
