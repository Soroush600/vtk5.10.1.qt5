# Stage 136 设计说明：Data Array Types

## 目标

Stage 136 扩展 `vtkDataArray` 的具体数组类型，加入：

```text
vtkIntArray
vtkDoubleArray
vtkUnsignedCharArray
```

前面阶段只有 `vtkFloatArray`。本阶段的目的，是让同一个 `vtkDataArray` 抽象接口下面可以挂接不同物理存储类型。

## 为什么这样设计

VTK 的数据数组不仅保存 float。

常见用途包括：

```text
int：点 ID、cell ID、分类标签
double：高精度坐标、标量、计算结果
unsigned char：颜色、mask、RGBA 像素
float：普通几何属性、法线、纹理坐标
```

如果所有数据都强行塞进 `vtkFloatArray`，就看不到 VTK 数组系统最关键的设计点：

```text
统一抽象接口 + 多种底层存储类型
```

## 共同接口

三个新数组都继承 `vtkDataArray`，并实现同一组虚函数：

```text
GetNumberOfTuples()
GetComponent(tuple, component)
SetComponent(tuple, component, value)
NewDeepCopy()
```

因此调用方可以只依赖基类：

```text
vtkDataArray* array = ...
array->GetComponent(0, 0)
```

调用方不需要立刻知道底层是 int、double、float 还是 unsigned char。

## 物理存储

每个数组类内部仍然只用一个 `std::vector`：

```text
vtkIntArray           -> std::vector<int>
vtkDoubleArray        -> std::vector<double>
vtkUnsignedCharArray  -> std::vector<unsigned char>
```

`NumberOfComponents` 仍然放在基类 `vtkDataArray` 中。

tuple 数量通过下面公式计算：

```text
numberOfTuples = values.size() / NumberOfComponents
```

这样可以直接复用前面 `vtkFloatArray` 的教学模型。

## unsigned char 的钳制

`vtkUnsignedCharArray` 常用于颜色和像素通道，因此写入时会把值限制在 `[0, 255]`：

```text
value < 0    -> 0
value > 255  -> 255
```

这让颜色数组的行为更贴近实际使用场景。

## 为什么不使用模板

真实 VTK 有更复杂的数据数组体系，也会涉及模板、宏分派和类型擦除。

本阶段暂时不用模板，是为了让学习顺序更清楚：

1. 先看到多个具体数组类。
2. 再看到它们共享 `vtkDataArray` 抽象接口。
3. 后续再解释 typed dispatch 为什么需要模板和宏。

因此 stage136 是 stage137 `typed-array-dispatch` 的前置基础。

## 本阶段边界

本阶段刻意不做：

- 不实现完整 `vtkDataArray` API。
- 不加入 `vtkIdTypeArray`、`vtkShortArray` 等更多类型。
- 不实现数组迭代器。
- 不实现模板分派。
- 不做二进制 IO 或文件读写类型映射。

这些内容会在后续 stage 分开讲。
