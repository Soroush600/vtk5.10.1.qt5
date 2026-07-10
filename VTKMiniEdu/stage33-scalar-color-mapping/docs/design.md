# Stage 33 设计说明：Scalar Color Mapping

## 目标

Stage 33 在 `vtkPointData` / `vtkCellData` 的基础上，让 mapper 能读取点标量并生成颜色 buffer。

新增能力：

```text
vtkOpenGLPolyDataMapper::GetColorBuffer()
点标量到 RGB 颜色的简单映射
scalarColor attribute 绑定
```

## 为什么需要这个阶段

在 VTK 中，标量和颜色不是同一个概念：

```text
标量：温度、压力、速度大小、材料编号等数值
颜色：最终传给渲染后端的 RGB/RGBA
```

Mapper 的职责之一，就是把数据属性转成渲染属性。Stage 33 先做一个最小版本：

```text
从 polyData.GetPointData()->GetScalars() 读取点标量
根据标量最小值和最大值归一化到 0..1
0 映射为蓝色
1 映射为红色
中间值线性插值
```

这为后续 `vtkLookupTable` 做铺垫。

## 主要设计

### 颜色 buffer

`vtkOpenGLPolyDataMapper` 新增：

```text
vtkOpenGLBufferObject ColorBuffer
GetColorBuffer()
```

它和顶点 buffer、法线 buffer 一样，按三角形展开后的顶点顺序保存数据。

例如一个三角形三个点的标量是：

```text
0, 5, 10
```

标量范围是：

```text
0..10
```

则颜色 buffer 为：

```text
(0.0, 0.0, 1.0)
(0.5, 0.0, 0.5)
(1.0, 0.0, 0.0)
```

### `scalarColor` attribute

`BindVertexArray()` 新增绑定：

```text
scalarColor -> ColorBuffer
```

`BuildShaderProgram()` 也注册：

```text
attribute vec3 scalarColor;
```

当前 demo 仍保留固定管线绘制兜底；测试关注的是现代 OpenGL mapper 的资源准备链路。

## 这样设计的好处

- 明确区分“数据值”和“渲染颜色”。
- 让 `vtkPointData::GetScalars()` 真正进入 mapper。
- 颜色 buffer 与 vertex buffer 使用同一套三角形展开顺序，便于理解 attribute 对齐关系。
- 为 Stage 34 的 `vtkLookupTable` 留出自然扩展点。
- 实现保持很短，避免一开始就引入完整色表系统。

## 做了哪些简化

Stage 33 暂时不实现：

```text
vtkLookupTable
用户自定义 scalar range
cell scalars
直接 RGB/RGBA 颜色数组
透明度
多分量标量选择
NaN 颜色
log scale
```

当前只实现：

```text
点标量
第 0 个 component
自动最小/最大范围
蓝到红线性映射
RGB 三分量 color buffer
scalarColor attribute 绑定
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage33.cpp
```

它验证：

```text
点标量可以被 mapper 读取
颜色 buffer 的 tuple 数和展开顶点数一致
0..10 标量范围被映射为蓝紫红
VAO 中存在 scalarColor attribute
shader program 中存在 scalarColor attribute location
```

再看源码：

```text
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkPolyData.h
MiniVTK/vtkPointData.h
MiniVTK/vtkFloatArray.h
```

最重要的调用链是：

```text
mapper.PrepareModernResources()
  -> BuildBufferObjects()
       -> polyData.GetPointData()->GetScalars()
       -> ComputeScalarRange()
       -> AppendScalarColor()
       -> ColorBuffer.Upload()
  -> BindVertexArray()
       -> scalarColor -> ColorBuffer
```
