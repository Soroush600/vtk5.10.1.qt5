# Stage 193 设计说明：Golden Data Test

## 目标

Stage 193 加入一个最小 golden data 比较器：

```text
vtkGoldenDataTest
```

它从 `vtkPolyData` 中捕获稳定的数据摘要，并把后续 reader/filter 输出与这份摘要比较。

## 为什么这样设计

Stage 192 比较的是渲染后的图像结果。对于数据管线来说，很多问题在进入 OpenGL 之前就能被发现，例如 reader 读错点数、filter 丢失 cell、bounds 变化异常。

本阶段只保留最小数据回归测试链路：

```text
vtkPolyData -> Summary -> Compare(actual)
```

这样可以把“数据正确性测试”和“渲染图像测试”分开理解。

## 新增类

新增：

```text
vtkGoldenDataTest
```

核心接口：

```text
Capture(data)
Compare(expectedSummary, actualData)
SetBoundsTolerance(value)
GetBoundsTolerance()
GetLastFailureReason()
```

内部摘要类型：

```text
vtkGoldenDataTest::Summary
```

保存：

```text
NumberOfPoints
NumberOfCells
BoundsValid
BoundsMin
BoundsMax
```

## 方法

`Capture()` 从 `vtkPolyData` 中提取：

```text
GetNumberOfPoints()
GetNumberOfCells()
GetBounds()
```

`Compare()` 按固定顺序比较：

```text
points
cells
bounds
```

第一个失败类别会写入 `LastFailureReason`，便于测试和调试。

## 这样做的好处

- 不依赖渲染窗口，也不依赖 OpenGL。
- 可以直接测试 reader/filter 输出。
- 摘要很小，便于阅读和手工构造。
- bounds 支持容差，能表达浮点计算误差。
- 和 stage192 形成互补：一个测图像，一个测数据。

## 测试覆盖

测试验证：

- 能捕获点数。
- 能捕获 cell 数。
- 能捕获 bounds。
- 相同数据应匹配。
- 匹配成功时失败原因为空。
- bounds 差异在容差内应通过。
- bounds 差异超过容差应失败。
- bounds 失败时能报告 `bounds`。
- 点数不一致时失败，并报告第一个不匹配类别 `points`。

## 和前面阶段的关系

Stage 192：

```text
vtkRegressionImageTestLite -> 比较渲染图像
```

Stage 193：

```text
vtkGoldenDataTest -> 比较数据管线输出摘要
```

完整 VTK 项目通常两类测试都会使用：数据测试更直接，图像测试覆盖最终显示结果。

## 本阶段边界

本阶段刻意不做：

- 不读写 golden 文件。
- 不比较每个点坐标。
- 不比较 point data/cell data 数组内容。
- 不比较拓扑连接细节。
- 不生成差异报告文件。
- 不和 CTest baseline 目录集成。

这些都可以在后续 stage 中继续拆小扩展。
