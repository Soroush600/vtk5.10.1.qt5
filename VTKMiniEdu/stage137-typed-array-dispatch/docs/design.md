# Stage 137 设计说明：Typed Array Dispatch

## 目标

Stage 137 加入教学版 `vtkTypedArrayDispatcher`。

它解决的问题是：

```text
调用方只有 vtkDataArray*
但算法内部希望知道真实数组类型
```

例如同一个 `vtkDataArray*` 可能实际指向：

```text
vtkFloatArray
vtkDoubleArray
vtkIntArray
vtkUnsignedCharArray
```

本阶段提供一个统一入口，把基类指针分派到类型化 worker。

## 核心接口

```text
vtkTypedArrayDispatcher::Dispatch(array, worker)
```

`worker` 是一个带模板调用运算符的对象：

```text
template <typename TArray>
void operator()(TArray* array, const char* typeName)
```

分派成功时，worker 收到真实数组类型指针和教学用类型名。

## 为什么这样设计

真实 VTK 中，很多算法需要面对不同数组类型：

```text
float scalars
double scalars
unsigned char colors
int labels
```

如果算法完全只使用 `vtkDataArray::GetComponent()`，代码最简单，但会失去类型信息。

如果算法到处手写类型判断，代码会变得重复。

typed dispatch 的思想是把类型判断集中起来：

```text
vtkDataArray* -> dispatcher -> typed worker
```

算法只负责写 worker，分派器负责识别具体数组类型。

## 当前实现方法

本阶段使用最直观的 `dynamic_cast`：

```text
if vtkFloatArray:
  worker(floatArray, "float")
if vtkDoubleArray:
  worker(doubleArray, "double")
if vtkIntArray:
  worker(intArray, "int")
if vtkUnsignedCharArray:
  worker(ucharArray, "unsigned char")
```

这不是最高性能实现，但非常适合源码学习：

1. 可以直接看到支持了哪些数组类型。
2. 可以直接看到每个类型如何进入 worker。
3. 不需要先理解复杂宏和模板展开。

## 和真实 VTK 的关系

真实 VTK 的数组分派体系更复杂，常见目标包括：

- 减少虚函数逐元素调用开销。
- 让算法拿到连续内存和真实 C++ value type。
- 在多个数组类型组合之间生成高效代码路径。
- 用宏或模板减少重复代码。

Stage 137 只提炼最小思想：

```text
把运行时数组对象转换成类型化算法入口
```

后续如果继续扩展，可以逐步把 `dynamic_cast` 替换成更接近 VTK 的模板分派。

## 本阶段边界

本阶段刻意不做：

- 不暴露原始内存指针。
- 不做多数组联合分派。
- 不生成类型组合矩阵。
- 不优化性能。
- 不实现 VTK 完整的 array dispatch 宏体系。

这些内容会在后续更深入的数据数组或算法优化阶段再展开。
