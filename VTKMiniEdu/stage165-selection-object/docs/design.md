# Stage 165 设计说明：Selection Object

## 目标

Stage 165 加入一个选择对象：

```text
vtkSelection
```

它保存多个 `vtkSelectionNode`，用于表达一次选择操作中可能同时包含的多组选择结果。

## 为什么这样设计

前面已经有：

```text
vtkSelectionNode       单个选择节点
vtkHardwarePickResult  单次硬件选择结果
```

单个 node 只能表达一种 field/content 组合。例如 actor 选择和 cell 选择应该放在不同节点中。Stage 165 加入 `vtkSelection`，把多个 node 组合成一个 selection 对象，为后续高亮和选择传递提供统一入口。

## 新增类

新增：

```text
vtkSelection
```

核心接口：

```text
AddNode()
GetNumberOfNodes()
GetNode()
Clear()
```

## 这样做的好处

- 允许一次选择包含多个语义节点。
- 为后续 mapper 高亮提供统一输入。
- 选择节点按值保存，生命周期简单，便于教学。
- 保留 node 的 field/content/id 结构，方便对照 VTK 的 selection 模型。

## 方法

`vtkSelection` 内部只维护一个节点数组：

```text
std::vector<vtkSelectionNode>
```

`AddNode()` 复制节点，`GetNode()` 返回内部节点指针，越界返回空指针。

## 测试覆盖

测试验证：

- 新 selection 默认没有节点。
- 可以加入 actor node。
- 可以加入 cell node。
- 节点数量正确累计。
- 节点 id 和 field type 被保留。
- 越界访问返回空指针。
- `Clear()` 移除所有节点。

## 和前面阶段的关系

Stage 164 加入 `vtkSelectionNode`。

Stage 165 加入 `vtkSelection` 管理多个 node。

学习路径是：

```text
先表达一个选择节点
再组合多个选择节点
最后把 selection 交给 mapper 或 actor 高亮
```

## 本阶段边界

本阶段刻意不做：

- 不实现选择合并。
- 不实现差集、交集或反选。
- 不保存 selection 属性字典。
- 不绑定 renderer 或 mapper。
- 不做 cell/point 高亮。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
