# Stage 140 设计说明：DataSet Overview

## 目标

Stage 140 加入 `vtkDataSetOverview`，对 stage121-140 的数据集深化内容做一次体系总览。

它连接这些核心对象：

```text
vtkDataObject
vtkDataSet
vtkPolyData
vtkImageData
vtkStructuredGrid
vtkRectilinearGrid
vtkUnstructuredGrid
vtkDataSetAttributes
vtkFieldData
vtkDataArray
vtkCellLocator
vtkPointLocator
vtkDataSetCopySummary
```

## 为什么需要总览

stage121-140 已经不再只是显示一个模型，而是在逐步形成 VTK 的数据模型骨架。

这些阶段分别引入了：

- 图像数据和 slice mapper。
- structured / rectilinear / unstructured grid。
- tetra / hexahedron / generic cell。
- cell locator 和 point locator。
- point data、cell data、field data。
- 多种 data array 类型和 typed dispatch。
- bounds cache。
- copy structure、shallow copy、deep copy 语义。

如果不做总览，这些类容易看成互不相关的小功能。

Stage 140 的作用是把它们整理成一张关系图。

## vtkDataSetOverview

`vtkDataSetOverview` 沿用之前 summary 类的模式：

```text
GetNumberOfObjects()
GetNumberOfRelations()
HasObject(name)
HasRelation(from, to)
BuildText()
```

它不参与渲染或数据处理，只作为代码化文档存在。

## 核心关系

数据模型主线是：

```text
vtkDataObject
  -> vtkFieldData

vtkDataSet
  -> vtkDataObject
  -> points / cells / bounds

vtkPolyData
vtkImageData
vtkStructuredGrid
vtkRectilinearGrid
vtkUnstructuredGrid
  -> vtkDataSet
```

属性数组主线是：

```text
vtkDataSetAttributes
  -> vtkDataArray

vtkPolyData
  -> point data
  -> cell data
```

空间查询主线是：

```text
vtkUnstructuredGrid -> vtkCellLocator
vtkUnstructuredGrid -> vtkPointLocator
```

复制语义主线是：

```text
vtkDataSetCopySummary -> vtkPolyData CopyStructure / ShallowCopy / DeepCopy
```

## 本阶段的意义

到 stage140，MiniVTK 的数据模型已经具备了几个 VTK 学习中非常关键的概念：

1. 数据对象和几何数据集的分层。
2. 多种数据集表达方式。
3. 几何、拓扑和属性数据分离。
4. 属性数组的类型系统。
5. bounds 缓存和 Modified 失效。
6. 数据复制语义。

这些内容是后续继续深化 pipeline、filter、reader/writer、mapper attribute binding 的基础。

## 本阶段边界

本阶段刻意不做：

- 不新增新的数据结构。
- 不重构已有数据集继承层次。
- 不实现图形化关系图。
- 不做自动代码扫描生成文档。

当前目标是把已有学习成果收束成可查询、可测试、可阅读的总览。
