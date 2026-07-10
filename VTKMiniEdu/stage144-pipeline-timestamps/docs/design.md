# Stage 144 设计说明：Pipeline Timestamps

## 目标

Stage 144 把 pipeline 中常见的三类时间戳拆开观察：

```text
算法 MTime        算法对象自己的修改时间
输出数据 MTime    vtkPolyData 输出数据自己的修改时间
执行时间          最近一次真正执行 RequestData 的时间
```

前面阶段已经能根据 `BuildTime` 做简单缓存判断，但学习者还看不清“算法改了”和“数据改了”是不是同一件事。本阶段给出三个明确入口：

```text
vtkPolyDataAlgorithm::GetAlgorithmMTime()
vtkPolyDataAlgorithm::GetOutputDataMTime()
vtkPolyDataAlgorithm::GetExecuteTime()
```

## 为什么这样设计

真实 VTK 的 demand-driven pipeline 大量依赖时间戳判断：

```text
如果算法参数更新了，输出可能需要重算。
如果输入数据更新了，下游可能需要重算。
如果最近执行时间晚于相关修改时间，可以复用已有输出。
```

教学版不直接搬完整 VTK 机制，而是先把时间戳拆成可读的小概念。这样后面的 stage145 再实现 demand-driven 判断时，规则会更容易理解。

## 三类时间的含义

### 算法 MTime

`GetAlgorithmMTime()` 直接返回算法对象的 `GetMTime()`。

例如调用：

```text
SetDebugName()
SetInputConnection()
SetUpdateExtent()
```

这些操作修改的是算法对象或算法连接关系，所以会推进算法 MTime。

### 输出数据 MTime

`GetOutputDataMTime()` 返回输出 `vtkPolyData` 的 `GetMTime()`。

例如调用：

```text
GetOutput()->AddPoint(...)
GetOutput()->AddTriangle(...)
GetOutput()->Clear()
```

这些操作修改的是输出数据本身，所以应该推进数据 MTime，而不是算法对象 MTime。

### 执行时间

`GetExecuteTime()` 当前等价于已有的 `BuildTime`。

这样做有两个好处：

- 保留前面阶段已经建立的缓存语义，不引入第二套执行时间。
- 让学习者知道 `BuildTime` 本质上就是“最近一次成功生成输出”的时间。

## 统一时间源

本阶段把 `vtkPolyData::Modified()` 接到 `vtkObject::Modified()` 的全局时间源上。

原因是 pipeline 判断经常需要比较不同对象的时间：

```text
算法 MTime 和输出数据 MTime
上游输出数据 MTime 和下游执行时间
输入修改时间和当前算法执行时间
```

如果每个类都有自己的局部计数器，这些时间值只能在类内部比较，不能跨对象比较。统一时间源后，`算法对象`、`输出数据对象`、`执行时间` 才能放在同一条时间线上。

## 测试覆盖

本阶段测试验证：

- 新算法还没有执行时间。
- `GetExecuteTime()` 和 `GetBuildTime()` 保持一致。
- `GetAlgorithmMTime()` 暴露算法对象 MTime。
- `GetOutputDataMTime()` 暴露输出数据 MTime。
- `Update()` 真正执行后，执行时间和输出数据 MTime 前进。
- cache hit 不改变执行时间。
- 修改算法对象只改变算法 MTime，不改变输出数据 MTime。
- 直接修改输出数据会改变输出数据 MTime。

## 本阶段边界

本阶段刻意不做：

- 不把 executive 的 request 规则改成完整 demand-driven。
- 不递归比较所有上游输入时间。
- 不实现 VTK 中完整的 `vtkTimeStamp` 类型。
- 不区分更多 pipeline 阶段的独立执行时间。

这些内容留给后续阶段继续拆解。
