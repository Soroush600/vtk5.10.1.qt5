# Stage 80 设计说明：DataSet Base

## 目标

Stage 80 提炼 `vtkDataSet`，让 `vtkPolyData` 不仅是 `vtkDataObject`，还是一个有几何结构的数据集：

```text
vtkObjectBase
  vtkObject
    vtkDataObject
      vtkDataSet
        vtkPolyData
```

这一阶段把点数量、cell 数量和 bounds 这些几何数据集公共能力放到 `vtkDataSet` 层。

## 为什么需要这个阶段

Stage 79 的 `vtkDataObject` 只表达“这是一个数据对象”。它不保证对象有点、有 cell，也不保证能计算 bounds。

但很多 VTK 算法和渲染流程需要的是“有几何结构的数据对象”。例如：

```text
根据 bounds 重置相机
统计点数和 cell 数
过滤器检查输入数据集是否为空
mapper 从数据集中读取几何结构
```

所以需要在 `vtkDataObject` 和 `vtkPolyData` 之间加入 `vtkDataSet`。

## 主要设计

新增 `vtkDataSet`：

```text
继承 vtkDataObject
提供 GetNumberOfPoints()
提供 GetNumberOfCells()
提供 GetBounds()
提供 SafeDownCast()
支持 IsA("vtkDataSet")
```

`vtkPolyData` 改为继承 `vtkDataSet`：

```text
原有 GetNumberOfPoints() / GetNumberOfCells() / GetBounds() 成为 vtkDataSet 接口的具体实现
GetDataObjectType() 仍然返回 VTK_POLY_DATA
IsA("vtkPolyData")、IsA("vtkDataSet")、IsA("vtkDataObject") 都成立
```

## 这样设计的好处

- 把“数据对象身份”和“几何数据集能力”分开。
- 后续 filter 可以面向 `vtkDataSet*` 编写，不必马上关心具体是 `vtkPolyData` 还是别的数据集。
- renderer、picker、camera reset 等逻辑可以依赖统一的 bounds 接口。
- 为后续 executive 和 request 机制提供更清晰的输入输出类型。

## 做了哪些简化

Stage 80 暂时不实现：

```text
vtkPointSet
vtkImageData
vtkStructuredGrid
cell 对象抽象
按 cell id 读取 vtkCell
```

当前只实现：

```text
vtkDataSet 基类
点数接口
cell 数接口
bounds 接口
SafeDownCast()
vtkPolyData 继承 vtkDataSet
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage80.cpp
```

再看源码：

```text
MiniVTK/vtkDataSet.h
MiniVTK/vtkPolyData.h
```

这一阶段的重点是理解：`vtkDataObject` 是更宽泛的数据容器身份，`vtkDataSet` 才开始承诺“这个对象有几何结构，可以查询点、cell 和 bounds”。
