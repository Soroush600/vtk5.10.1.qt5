# Stage 159 设计说明：Pipeline Case Study

## 目标

Stage 159 加入一个完整 pipeline 阅读样例：

```text
vtkPipelineCaseStudy
```

它把 source、filter、mapper 串成一条固定链路：

```text
vtkSphereSource -> vtkPolyDataNormals -> vtkPolyDataMapper
```

用于集中观察 MiniVTK 中一次典型数据管线如何连接和更新。

## 为什么这样设计

前面阶段分别实现了算法、端口、request、information、cache、profiler 和调试输出。单独看每个类时，容易忽略它们在真实使用中的组合关系。Stage 159 用一个很小的 case study 把这些概念放回一条可运行链路里。

这个类不追求通用场景构建器，而是作为源码阅读入口：

```text
source 产生数据
filter 消费上游输出并产生新数据
mapper 拉动上游 pipeline 更新
```

## 新增类

新增：

```text
vtkPipelineCaseStudy
```

核心接口：

```text
BuildSphereNormalsPipeline()
Update()
GetSource()
GetFilter()
GetMapper()
GetOutput()
```

## 这样做的好处

- 把分散的 pipeline 概念组织成一个可读样例。
- 保留真实对象之间的连接关系，不使用伪造数据。
- mapper 仍然通过 `Update()` 拉动上游，能观察 demand-driven pipeline 的入口。
- 后续可以在这个样例上继续叠加 profiler、debug graph 和 information dump。

## 方法

`BuildSphereNormalsPipeline()` 做三件事：

```text
配置 sphere source 的半径和分辨率
把 source output port 连接到 normals filter
把 filter output port 连接到 mapper
```

`Update()` 只调用 mapper 的 `Update()`。这能展示一个重要事实：应用层通常不直接逐个更新所有算法，而是从下游消费端触发上游更新。

## 测试覆盖

测试验证：

- case study 暴露 source、filter、mapper。
- source 的 output port 连接到 filter。
- filter 的 output port 连接到 mapper。
- `Update()` 后输出 26 个点。
- `Update()` 后输出 48 个三角形。

## 和前面阶段的关系

Stage 146 解释 source/filter/sink 角色。

Stage 147 到 Stage 149 展示多输入、append 和 pass-through filter。

Stage 159 把 source-filter-mapper 组合成一个完整案例。

学习路径是：

```text
先理解单个算法
再理解端口连接
最后通过 case study 阅读一次完整链路
```

## 本阶段边界

本阶段刻意不做：

- 不做通用 pipeline builder。
- 不支持运行时替换任意 source/filter/mapper。
- 不加载外部文件。
- 不自动生成调试报告。
- 不改变 mapper 或 executive 的执行逻辑。

这些内容留给后续 stage 扩展。

本阶段刻意不做：

- 不修改 `vtkInformation` 的存储结构。
- 不枚举所有 integer/string/extent/double-vector key。
- 不实现 JSON 或 Graphviz 输出。
- 不把 dump 自动接入 executive 日志。
- 不处理大型数组或二进制数据。

这些内容留给后续 stage 扩展。
