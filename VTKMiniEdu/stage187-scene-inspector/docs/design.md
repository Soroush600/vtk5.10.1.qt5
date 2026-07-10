# Stage 187 设计说明：Scene Inspector

## 目标

Stage 187 加入一个场景检查器：

```text
vtkSceneInspector
```

它记录 renderer、actor、mapper 和 data 的结构关系，并输出可读场景报告。

## 为什么这样设计

VTK 场景结构通常是：

```text
RenderWindow -> Renderer -> Actor -> Mapper -> Data
```

真实对象之间通过指针连接，阅读源码时不容易快速看出当前场景里有哪些 renderer、actor 使用哪个 mapper、mapper 对应哪类数据。本阶段先做一个手工登记的 inspector，用最少代码表达这条结构链。

## 新增类

新增：

```text
vtkSceneInspector
```

核心接口：

```text
AddRenderer(name, layer)
AddActor(rendererName, actorName, mapperName, dataName)
GetNumberOfRenderers()
GetRendererName(index)
GetNumberOfActors(rendererName)
GetActorName(rendererName, actorIndex)
BuildReport()
```

## 方法

内部保存：

```text
RendererInfo:
  Name
  Layer
  Actors[]

ActorInfo:
  Name
  MapperName
  DataName
```

`BuildReport()` 输出：

```text
Renderer main layer=2
  surface mapper=vtkOpenGLPolyDataMapper data=vtkPolyData
```

## 这样做的好处

- 把场景对象链变成可读文本。
- 不依赖真实 renderer 遍历，测试稳定。
- 为后续 property editor、camera panel 和 console command 做准备。
- 和 pipeline inspector 互补：一个看数据流，一个看场景图。

## 测试覆盖

测试验证：

- 新 inspector 初始没有 renderer。
- 能添加一个 renderer。
- 能给 renderer 添加两个 actor。
- 能统计 renderer 数量。
- 能统计某个 renderer 下的 actor 数量。
- 能按索引读取 renderer 和 actor 名称。
- report 包含 renderer layer。
- report 包含 actor 的 mapper 和 data 信息。

## 和前面阶段的关系

Stage 186：

```text
vtkPipelineInspector -> 查看算法节点和端口连接
```

Stage 187：

```text
vtkSceneInspector -> 查看 renderer、actor、mapper、data 关系
```

两者合在一起，可以从 pipeline 数据流和 render scene 结构两个角度阅读 MiniVTK。

## 本阶段边界

本阶段刻意不做：

- 不自动遍历真实 `vtkRenderer`。
- 不读取 actor 的真实 mapper 指针。
- 不导出 JSON。
- 不输出 DOT 图。
- 不处理 assembly 层级。

这些内容可以在后续源码阅读和调试工具阶段继续扩展。
