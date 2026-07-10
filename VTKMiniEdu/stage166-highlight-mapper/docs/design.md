# Stage 166 设计说明：Highlight Mapper

## 目标

Stage 166 让 mapper 支持 selection 高亮状态：

```text
vtkPolyDataMapper::SetSelection()
```

它从 `vtkSelection` 中提取 cell id 和 point id，并在 mapper 中保存高亮列表。

## 为什么这样设计

前面已经有：

```text
vtkSelectionNode       表达 field/content/id
vtkSelection           保存多个 selection node
```

选择对象如果不能影响显示，就还停留在数据结构层。Stage 166 把 selection 接到 mapper 层，让 mapper 能知道哪些 cell 或 point 需要高亮。这里先保存 id 列表，不改变 OpenGL 绘制颜色，保持阶段小而清晰。

## 修改类

修改：

```text
vtkPolyDataMapper
```

新增接口：

```text
SetSelection(const vtkSelection*)
ClearSelection()
GetNumberOfHighlightedCells()
GetNumberOfHighlightedPoints()
IsCellHighlighted(id)
IsPointHighlighted(id)
```

## 这样做的好处

- selection 数据结构开始进入渲染链路。
- mapper 统一处理 cell/point 高亮 id，actor 级高亮仍保留在 actor/property 层。
- 不立即改 OpenGL 绘制，避免把选择模型和渲染细节混在一个阶段。
- 后续可以在 OpenGL mapper 中根据这些 id 改变颜色或绘制 overlay。

## 方法

`SetSelection()` 遍历所有 selection node：

```text
CellSelection  -> HighlightedCells
PointSelection -> HighlightedPoints
```

actor selection 暂时不进入 mapper 内部列表，因为 actor 级高亮已有 `vtkActor` 的高亮颜色机制。

## 测试覆盖

测试验证：

- mapper 从 selection 中统计高亮 cell 数量。
- mapper 从 selection 中统计高亮 point 数量。
- mapper 能判断指定 cell id 是否高亮。
- mapper 能判断指定 point id 是否高亮。
- `ClearSelection()` 清空高亮列表。

## 和前面阶段的关系

Stage 164 加入 `vtkSelectionNode`。

Stage 165 加入 `vtkSelection` 管理多个 node。

Stage 166 把 selection 交给 mapper，用于后续显示高亮。

学习路径是：

```text
先表达一个选择节点
再组合多个选择节点
最后把 selection 交给 mapper 或 actor 高亮
```

## 本阶段边界

本阶段刻意不做：

- 不修改 OpenGL 绘制颜色。
- 不支持高亮线宽、点大小或材质。
- 不处理 actor selection。
- 不去重 id。
- 不验证 id 是否真实存在于输入数据中。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
