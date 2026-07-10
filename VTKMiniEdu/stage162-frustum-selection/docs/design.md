# Stage 162 设计说明：Frustum Selection

## 目标

Stage 162 加入一个由屏幕矩形生成的选择视锥：

```text
vtkSelectionFrustum
```

它把标准化屏幕矩形和 near/far 深度转换为 8 个三维角点，用来表达后续框选的空间范围。

## 为什么这样设计

前面已经有：

```text
vtkAreaPicker          屏幕矩形区域
vtkPicker              单点射线拾取
```

屏幕矩形只能说明“用户框了哪里”，还不能说明三维空间中哪些对象应该被选中。真实 VTK 会把矩形反投影成 selection frustum。Stage 162 先做教学版视锥数据结构，为后续 selection node 和 frustum selection 打基础。

## 新增类

新增：

```text
vtkSelectionFrustum
```

核心接口：

```text
BuildFromNormalizedRectangle(xmin, ymin, xmax, ymax, nearDepth, farDepth)
IsValid()
GetNumberOfCorners()
GetCorner(index)
```

## 这样做的好处

- 把“屏幕框选”和“三维选择体”拆开，职责更清楚。
- 不依赖真实相机矩阵，先用标准化坐标讲清楚视锥的角点结构。
- 8 个角点是后续平面裁剪、包围盒测试和 selection object 的共同基础。
- 可以和 `vtkAreaPicker` 组合：area picker 处理输入区域，frustum 表达三维区域。

## 方法

本阶段使用标准化矩形：

```text
xmin/ymin/xmax/ymax
```

near 平面的角点使用：

```text
(x * nearDepth, y * nearDepth, -nearDepth)
```

far 平面的角点使用：

```text
(x * farDepth, y * farDepth, -farDepth)
```

这模拟透视投影下远平面随深度放大的效果。

## 测试覆盖

测试验证：

- 新 frustum 默认无效。
- 合法标准化矩形会生成有效 frustum。
- 有效 frustum 暴露 8 个角点。
- near 平面角点使用 near depth。
- far 平面角点按 far depth 放大。
- 反向 x 范围会被拒绝。

## 和前面阶段的关系

Stage 161 保存屏幕矩形区域。

Stage 162 把矩形区域提升为三维选择视锥。

学习路径是：

```text
先能点选
再能框选屏幕区域
再把屏幕区域提升为三维选择体
```

## 本阶段边界

本阶段刻意不做：

- 不读取真实相机投影矩阵。
- 不计算视锥 6 个平面。
- 不测试 actor 或 cell 是否落入视锥。
- 不和 renderer 自动连接。
- 不处理正交投影。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
