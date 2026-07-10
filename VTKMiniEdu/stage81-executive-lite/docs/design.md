# Stage 81 设计说明：Executive Lite

## 目标

Stage 81 加入极简 `vtkExecutive`，让算法更新从“算法自己直接执行”开始过渡到“由 executive 调度”：

```text
vtkPolyDataAlgorithm::Update()
  -> vtkExecutive::Update()
    -> vtkPolyDataAlgorithm::UpdateInternal()
      -> RequestData()
```

这一阶段不实现完整 VTK executive，只建立最小调度入口。

## 为什么需要这个阶段

前面的 `vtkPolyDataAlgorithm::Update()` 同时负责：

```text
接收 Update 调用
判断 MTime 缓存
调用 RequestData()
记录执行次数
```

真实 VTK 中，这些职责会逐步转移到 executive 和 request 机制里。Stage 81 先把调度入口拆出来，为后续 `REQUEST_DATA`、`vtkInformation` 和多输入多输出打基础。

```text
算法仍然保存输出数据
算法仍然判断缓存
executive 先负责接收 Update 并转发
```

## 主要设计

新增 `vtkExecutive`：

```text
SetAlgorithm()
GetAlgorithm()
Update()
GetUpdateCount()
```

`vtkPolyDataAlgorithm` 新增：

```text
vtkExecutive Executive
GetExecutive()
UpdateInternal()
```

外部仍然调用 `algorithm.Update()`。区别是现在 `Update()` 先进入 executive，再由 executive 调用 `UpdateInternal()`。

## 这样设计的好处

- 为后续 request-driven pipeline 留出明确扩展点。
- 保持现有算法和 mapper 调用方式不变，学习成本低。
- 测试可以区分“Update 被调用”和“RequestData 真的执行”。
- 缓存判断暂时仍在算法里，避免一次性引入过多机制。

## 做了哪些简化

Stage 81 暂时不实现：

```text
REQUEST_DATA
REQUEST_INFORMATION
vtkInformation
输入端口向量
多输出端口
update extent
```

当前只实现：

```text
executive 保存算法指针
algorithm 拥有一个 executive
Update 调用经过 executive
executive 统计 Update 调用次数
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage81.cpp
```

再看源码：

```text
MiniVTK/vtkExecutive.h
MiniVTK/vtkPolyDataAlgorithm.h
```

这一阶段的重点是理解：executive 不是新的数据处理算法，它是 pipeline 调度层。Stage 81 只是把这个调度层放进调用链。
