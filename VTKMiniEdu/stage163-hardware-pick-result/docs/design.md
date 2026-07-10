# Stage 163 设计说明：Hardware Pick Result

## 目标

Stage 163 加入一个硬件选择结果对象：

```text
vtkHardwarePickResult
```

它从 `vtkHardwareSelector` 中复制一次选择结果，把 selected id 和绝对屏幕坐标封装成独立对象。

## 为什么这样设计

前面已经有：

```text
vtkSelectionPass       把 id 编码到颜色
vtkHardwareSelector    维护选择 buffer 和当前选中像素
```

但 selector 同时负责区域、离屏 buffer、id 渲染和当前选择状态。Stage 163 把“这一次选中了什么”抽成 `vtkHardwarePickResult`，让选择结果可以传递给后续 selection node、selection object 或 UI 高亮逻辑。

## 新增类

新增：

```text
vtkHardwarePickResult
```

核心接口：

```text
Capture(vtkHardwareSelector*)
IsValid()
GetId()
GetScreenX()
GetScreenY()
Clear()
```

## 这样做的好处

- selector 可以继续专注硬件选择过程。
- pick result 是值对象风格，适合传给后续选择结构。
- 测试可以直接验证 id 和屏幕坐标，不需要窗口交互。
- 后续 `vtkSelectionNode` 可以从 result 中读取选择 id。

## 方法

`Capture()` 的逻辑很直接：

```text
如果 selector 为空或 selected id 为 0，则无效
否则复制 selected id、screen x、screen y
```

`Clear()` 会把 id 设为 0，坐标设为 -1。

## 测试覆盖

测试验证：

- 从 selector 捕获有效 id。
- 捕获绝对屏幕 x 坐标。
- 捕获绝对屏幕 y 坐标。
- 捕获后 result 有效。
- `Clear()` 后 result 无效。

## 和前面阶段的关系

Stage 133 引入 `vtkHardwareSelector`。

Stage 163 把 selector 内部状态提炼成选择结果对象。

学习路径是：

```text
先能编码和读取 id
再把 id 变成 pick result
最后把 result 放进 selection node
```

## 本阶段边界

本阶段刻意不做：

- 不存 actor 指针。
- 不区分 point/cell/actor 选择类型。
- 不保存多个结果。
- 不绑定 renderer。
- 不改变硬件选择渲染流程。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
