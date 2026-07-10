# Stage 164 设计说明：Selection Node

## 目标

Stage 164 加入一个选择节点：

```text
vtkSelectionNode
```

它表达一次选择的基本语义：选择的是 actor、cell 还是 point，以及选择内容是硬件 id、cell id 还是 point id。

## 为什么这样设计

前面已经有：

```text
vtkHardwarePickResult  单次硬件拾取结果
vtkAreaPicker          屏幕矩形框选
vtkSelectionFrustum    三维选择视锥
```

这些对象能得到“命中的 id”，但还没有表达“这个 id 属于什么层级”。真实 VTK 用 `vtkSelectionNode` 表达选择节点。Stage 164 加入教学版节点，让后续 `vtkSelection` 可以保存多个节点。

## 新增类

新增：

```text
vtkSelectionNode
```

核心接口：

```text
SetFieldType()
GetFieldType()
SetContentType()
GetContentType()
AddId()
GetNumberOfIds()
GetId()
ClearIds()
```

## 这样做的好处

- 把“选择到哪些 id”和“这些 id 的语义”放在一个对象里。
- 为下一阶段 `vtkSelection` 保存多个节点做准备。
- 不依赖 renderer 或 OpenGL，适合单元测试。
- 让 actor/cell/point 三个层级在代码中显式出现，便于对照 VTK selection 模型。

## 方法

本阶段只保存两类枚举和一个 id 列表：

```text
FieldType   = ActorSelection / CellSelection / PointSelection
ContentType = HardwareIdSelection / CellIdSelection / PointIdSelection
Ids         = int 列表
```

## 测试覆盖

测试验证：

- 默认 field type 是 actor。
- 默认 content type 是 hardware id。
- 新节点 id 列表为空。
- 可以设置 cell selection。
- 可以追加多个 id，并保持顺序。
- 可以设置 point id content type。
- 可以清空 id 列表。

## 和前面阶段的关系

Stage 163 把硬件拾取结果封装成对象。

Stage 164 把拾取结果进一步放入 selection node 语义中。

学习路径是：

```text
先能编码和读取 id
再把 id 变成 pick result
最后把 result 放进 selection node
```

## 本阶段边界

本阶段刻意不做：

- 不保存 actor 指针。
- 不保存属性字典。
- 不支持反选或布尔组合。
- 不实现序列化。
- 不把 pick result 自动转换成 node。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
