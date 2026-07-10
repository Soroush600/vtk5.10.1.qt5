# Stage 156 设计说明：Executive Debug Graph

## 目标

Stage 156 加入一个教学用 executive 调试图导出器：

```text
vtkExecutiveDebugGraph
```

它读取 `vtkExecutive` 已记录的 request 历史，把执行阶段输出成可读的节点和边。

## 为什么这样设计

前面阶段已经把一次 `Update()` 拆成了三个请求：

```text
REQUEST_INFORMATION
REQUEST_UPDATE_EXTENT
REQUEST_DATA
```

这些请求已经由 `vtkExecutive` 顺序记录。Stage 156 不改变执行流程，只把这段历史转换成调试文本，让学习者直接看到 pipeline 调度的先后关系。

## 新增类

新增：

```text
vtkExecutiveDebugGraph
```

核心接口：

```text
Dump(const vtkExecutive*)
```

它是一个只读观察者，不拥有 executive，也不触发 `Update()`。

## 输出形式

输出文本分成两部分：

```text
nodes:
  REQUEST_INFORMATION
  REQUEST_UPDATE_EXTENT
  REQUEST_DATA

edges:
  REQUEST_INFORMATION -> REQUEST_UPDATE_EXTENT
  REQUEST_UPDATE_EXTENT -> REQUEST_DATA
```

节点表示 executive 经历过的 request。

边表示相邻 request 的执行顺序。

## 这样做的好处

- 调试逻辑和执行逻辑分离，避免为了显示信息污染 pipeline。
- 输出是普通字符串，测试、日志和后续可视化都能复用。
- 每个 request 的名字仍然来自 `vtkExecutive`，避免调试器维护另一套状态。
- 先做线性图，保留教学清晰度，后续再扩展到多算法、多输入和递归 pipeline 图。

## 测试覆盖

测试验证：

- `Dump()` 输出 `REQUEST_INFORMATION`。
- `Dump()` 输出 `REQUEST_UPDATE_EXTENT`。
- `Dump()` 输出 `REQUEST_DATA`。
- `Dump()` 输出 `REQUEST_INFORMATION -> REQUEST_UPDATE_EXTENT`。
- `Dump()` 输出 `REQUEST_UPDATE_EXTENT -> REQUEST_DATA`。

## 和前面阶段的关系

Stage 143 引入 request 对象。

Stage 144 到 Stage 155 逐步加入时间戳、缓存跳过、错误和进度传播。

Stage 156 开始把 executive 的内部行为整理成调试视图。

学习路径是：

```text
先能执行 request
再能记录 request
最后能把 request 历史输出成图
```

## 本阶段边界

本阶段刻意不做：

- 不修改 `vtkExecutive::Update()`。
- 不递归遍历上游算法。
- 不输出 Graphviz DOT 文件。
- 不记录每个 request 的耗时。
- 不把调试图渲染到 3D 窗口。

这些内容留给后续 profiler 和 pipeline 可视化阶段。
