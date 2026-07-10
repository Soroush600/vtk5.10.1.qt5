# Stage 160 设计说明：Pipeline Overview

## 目标

Stage 160 加入一个 pipeline 总览类：

```text
vtkPipelineOverview
```

它用一段短文本总结 MiniVTK pipeline 中几个核心概念的职责：

```text
Algorithm
Executive
Request
Information
Mapper
```

这个阶段是 141-160 这一组 pipeline 主题的收束点。

## 为什么这样设计

Stage 141 到 Stage 159 已经逐步加入 typed information key、executive request、时间戳、demand-driven cache、多输入 filter、streaming、abort、progress、error、debug graph、profiler、information dump 和 case study。

这些内容已经足够多，如果没有一个小总览，学习者容易只记住类名而忘记职责边界。Stage 160 用一个静态 overview 把概念关系压缩成可读入口。

它不是运行时组件，而是源码学习用索引。

## 新增类

新增：

```text
vtkPipelineOverview
```

核心接口：

```text
Describe()
```

## 这样做的好处

- 作为阶段组结尾，给后续阅读提供概念地图。
- 不改变任何执行逻辑，因此不会干扰前面已经建立的 pipeline 行为。
- 文本输出可以被测试，也可以直接复制到文档或调试输出。
- 把 `Algorithm -> Executive -> Request -> Information -> Mapper` 的关系放在一个地方。

## 方法

`Describe()` 返回固定字符串。字符串中刻意保留核心英文类族名，便于和源码文件名对应：

```text
Algorithm: source/filter 承载工作
Executive: 调度 request
Request: 表示阶段
Information: 携带 key/value
Mapper: 从下游拉动更新
```

## 测试覆盖

测试验证：

- overview 文本包含 `Algorithm`。
- overview 文本包含 `Executive`。
- overview 文本包含 `Information`。
- overview 文本包含 `Request`。
- overview 文本包含 `Mapper`。

## 和前面阶段的关系

Stage 141-145 建立 information、request、timestamp 和 demand-driven cache。

Stage 146-151 展示 pipeline 角色、多输入 filter、append、pass-through 和 streaming。

Stage 152-159 展示 abort、progress/error 转发、debug 工具、profiler、information dump 和 case study。

Stage 160 做概念总览。

学习路径是：

```text
先分阶段实现
再通过 case study 运行
最后用 overview 回看概念关系
```

## 本阶段边界

本阶段刻意不做：

- 不新增执行行为。
- 不生成长篇文档。
- 不递归分析实际 pipeline 对象。
- 不输出图结构。
- 不替代 `docs/design.md`。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
