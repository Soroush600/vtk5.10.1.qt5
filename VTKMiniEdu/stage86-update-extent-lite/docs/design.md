# Stage 86 设计说明：Update Extent Lite

## 目标

Stage 86 加入轻量 update extent，让算法可以把“希望更新的数据范围”写入 pipeline request：

```text
vtkPolyDataAlgorithm::SetUpdateExtent({x0, x1, y0, y1, z0, z1})
  -> vtkExecutive::Update()
    -> vtkPipelineRequest
      -> vtkInformation("update-extent" = 6 integers)
```

这一阶段只传递 extent 元信息，不做真正的流式分块计算。

## 为什么需要这个阶段

真实 VTK 的 demand-driven pipeline 不一定总是要求算法生成完整数据。它会通过 request/information 传递 update extent，表达下游当前需要的数据区域。例如：

```text
图像数据只更新一个子区域
分块数据只读取一个 piece
大型数据集按需生成局部结果
```

MiniVTK 现在还没有图像数据和流式分块，但可以先学习这个关键概念：extent 是 pipeline 调度信息，不是几何数据本身。

## 主要设计

`vtkInformation` 新增：

```text
SetExtent(key, int[6])
GetExtent(key, output[6], default[6])
Has(key) 能识别 extent key
```

`vtkPolyDataAlgorithm` 新增：

```text
SetUpdateExtent(int[6])
ClearUpdateExtent()
GetUpdateExtent(int[6])
```

`vtkExecutive::Update()` 在创建 `REQUEST_DATA` request 时：

```text
如果算法有 update extent，则写入 request information 的 "update-extent"
如果算法清除了 update extent，则不写入该 key
```

## 这样设计的好处

- 把 extent 放在 request information 中，符合 VTK 管线“用信息对象传递调度上下文”的方向。
- 算法 API 仍然简单，只需要设置或清除 update extent。
- 不改变现有 source/filter 的实际数据生成逻辑，避免一次性引入流式管线复杂度。
- 为后续 progress、debug trace、reader 分块读取打基础。

## 做了哪些简化

Stage 86 暂时不实现：

```text
vtkStreamingDemandDrivenPipeline
WHOLE_EXTENT
UPDATE_PIECE_NUMBER
UPDATE_NUMBER_OF_PIECES
算法按 extent 裁剪输出
图像数据 extent
```

当前只实现：

```text
6 元整数 extent
vtkInformation 保存 extent
vtkPolyDataAlgorithm 保存可选 update extent
executive 把 extent 写入 REQUEST_DATA request
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage86.cpp
```

再看源码：

```text
MiniVTK/vtkInformation.h
MiniVTK/vtkPolyDataAlgorithm.h
```

这一阶段的重点是理解：update extent 是“下游请求的范围”，它先作为元信息在 request 里流动，是否真的影响数据生成由具体算法决定。
