# Stage 158 设计说明：Information Debug Dump

## 目标

Stage 158 加入一个教学用 information 调试输出器：

```text
vtkInformationDebugDump
```

它把 request 中的 `vtkInformation` 内容转换成可读字符串，帮助学习者看到 executive 传递了哪些控制信息。

## 为什么这样设计

前面阶段已经引入了：

```text
vtkInformation
vtkInformationKey
vtkPipelineRequest
vtkExecutive
```

但如果只能通过断点查看信息对象，学习成本仍然很高。Stage 158 用一个独立 dumper 把常见 request key 输出成文本，让 request 的数据负载变得可观察。

## 新增类

新增：

```text
vtkInformationDebugDump
```

核心接口：

```text
Dump(const vtkInformation*)
```

当前输出两个教学重点：

```text
request-name
update-extent
```

这两个 key 能直接对应 `REQUEST_UPDATE_EXTENT` 阶段的调度语义。

## 这样做的好处

- 调试输出和 `vtkInformation` 存储逻辑分离。
- 输出是普通字符串，方便测试、日志和后续 UI 展示。
- 先覆盖 request 中最关键的 key，避免过早把 `vtkInformation` 做成完整反射系统。
- 学习者可以把输出和 `vtkExecutiveDebugGraph` 对照阅读：图说明阶段顺序，dump 说明阶段携带的数据。

## 方法

本阶段采用白名单式 dump：

```text
如果有 request-name，则输出字符串值
如果有 update-extent，则输出 6 元 extent
```

这样做比一次性暴露所有内部 map 更克制，也更符合当前教学目标。

## 测试覆盖

测试验证：

- dumper 输出 `request-name = REQUEST_UPDATE_EXTENT`。
- dumper 输出 `update-extent = [0, 5, 0, 6, 0, 7]`。

## 和前面阶段的关系

Stage 143 开始把 update 拆成 request。

Stage 156 输出 request 调度顺序。

Stage 158 输出 request 携带的 information 内容。

学习路径是：

```text
先看到有哪些 request
再看到 request 的顺序
最后看到 request 中携带了什么数据
```

## 本阶段边界

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
