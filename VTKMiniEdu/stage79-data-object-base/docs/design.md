# Stage 79 设计说明：Data Object Base

## 目标

Stage 79 提炼 `vtkDataObject`，让 `vtkPolyData` 从一个孤立数据类变成 VTK 风格的数据对象：

```text
vtkObjectBase
  vtkObject
    vtkDataObject
      vtkPolyData
```

这一阶段只建立类型层次，不引入完整 pipeline。

## 为什么需要这个阶段

前面的 `vtkPolyData` 已经能保存点、cell 和属性数组，但它还不是统一的数据对象。后续的 pipeline、algorithm output、reader、filter 都需要用一个共同基类来表达“算法输出的数据”。

`vtkDataObject` 的作用是：

```text
提供数据对象公共类型入口
提供数据对象类型枚举
让 pipeline 可以先处理 vtkDataObject*，再向下判断具体类型
```

这为下一阶段提炼 `vtkDataSet` 做准备。

## 主要设计

新增 `vtkDataObject`：

```text
继承 vtkObject
提供 GetDataObjectType()
提供 SafeDownCast()
支持 IsA("vtkDataObject")
```

`vtkPolyData` 改为继承 `vtkDataObject`：

```text
GetDataObjectType() 返回 VTK_POLY_DATA
IsA("vtkPolyData") 继续可用
通过 vtkDataObject* 可以访问数据对象公共接口
```

`vtkTypes.h` 新增教学版数据对象类型常量：

```text
VTK_DATA_OBJECT
VTK_POLY_DATA
```

## 这样设计的好处

- 让后续 pipeline 可以先面向 `vtkDataObject` 编程。
- 保留 VTK 常见的 `IsA()` / `SafeDownCast()` 使用方式。
- 把“是什么数据对象”和“这个数据对象里有什么几何”分开。
- 为 `vtkDataSet`、多输出端口和 request 机制铺路。

## 做了哪些简化

Stage 79 暂时不实现：

```text
field data
data object information
pipeline information keys
完整 VTK 数据对象类型表
vtkDataSet
```

当前只实现：

```text
vtkDataObject 基类
GetDataObjectType()
SafeDownCast()
vtkPolyData 继承 vtkDataObject
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage79.cpp
```

再看源码：

```text
MiniVTK/vtkDataObject.h
MiniVTK/vtkPolyData.h
MiniVTK/vtkTypes.h
```

这一阶段的重点是理解：`vtkDataObject` 不关心点、cell、bounds 这些几何细节，它只提供“这是一个数据对象”的共同身份。
