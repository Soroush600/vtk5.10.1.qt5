# Stage 173 设计说明：Clip Plane Widget Demo

## 目标

Stage 173 把交互式平面 widget 和裁剪 filter 串起来：

```text
vtkPlaneWidget -> vtkClipPlaneWidgetConnector -> vtkClipPolyData
```

本阶段新增一个很小的连接类，让 widget 的 origin/normal 可以驱动 clipper 的裁剪平面。

## 为什么这样设计

Stage 172 已经有：

```text
vtkPlaneWidget
```

更早的阶段已经有：

```text
vtkPlane
vtkClipPolyData
```

如果只是把这些对象都放进 demo，学习价值有限。Stage 173 明确加入一个可测试的中间对象，表达真实 VTK 应用中的常见模式：

```text
交互对象改变参数
参数同步到算法
算法重新执行产生新输出
```

## 新增类

新增：

```text
vtkClipPlaneWidgetConnector
```

核心接口：

```text
SetPlaneWidget(widget)
GetPlaneWidget()
SetClipper(clipper)
GetClipper()
UpdateClipPlane()
```

## 方法

`UpdateClipPlane()` 做一件事：

```text
读取 widget.GetOrigin()
读取 widget.GetNormal()
调用 clipper.SetPlane(origin, normal)
```

如果没有 widget 或 clipper，返回 `false`，避免空指针访问。

## 这样做的好处

- 明确展示 widget 如何驱动 pipeline 参数。
- 不把交互逻辑塞进 `vtkClipPolyData`。
- 不让 `vtkPlaneWidget` 直接依赖具体 filter。
- 连接类很小，便于阅读和替换。
- 测试可以验证裁剪输出变化，而不依赖真实窗口交互。

## 测试覆盖

测试构造两个三角形：

```text
x = -1 的三角形
x =  2 的三角形
```

然后：

```text
widget plane at x = 0, normal +X -> 只保留 x = 2 的三角形
widget plane at x = 3, normal +X -> 全部裁掉
```

同时验证：

- connector 有 widget 和 clipper 时更新成功。
- widget origin 改变后再次同步会改变裁剪结果。
- 缺少 widget 时更新失败。

## 和前面阶段的关系

Stage 172：

```text
vtkPlaneWidget 保存交互平面参数
```

Stage 173：

```text
vtkPlaneWidget 的参数驱动 vtkClipPolyData
```

这一步把“交互”和“数据处理管线”连接起来，是理解 VTK widget 应用模式的重要节点。

## 本阶段边界

本阶段刻意不做：

- 不在窗口里真实绘制可拖动平面。
- 不自动监听 widget 修改事件。
- 不自动调用 mapper 或 render window 刷新。
- 不实现复杂裁剪插值，只沿用已有 `vtkClipPolyData` 的整三角形保留/丢弃逻辑。
- 不让 connector 管理对象生命周期。

这些内容留给后续 stage 扩展。
