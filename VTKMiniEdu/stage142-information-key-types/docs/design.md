# Stage 142 设计说明：Information Key Types

## 目标

Stage 142 在 `vtkInformationKey` 之上加入类型化 key。

新增三个教学版 key 类型：

```text
vtkInformationIntegerKey
vtkInformationStringKey
vtkInformationDoubleVectorKey
```

它们分别封装：

```text
integer
string
double-vector
```

## 和 Stage 141 的关系

Stage 141 解决的是 key 的身份问题：

```text
Name + Location -> FullName
```

Stage 142 解决的是 key 的值类型问题：

```text
这个 key 应该读写 int？
这个 key 应该读写 string？
这个 key 应该读写 double vector？
```

这两个问题分开处理，可以让 information 系统更清楚。

## 当前接口

整数 key：

```text
vtkInformationIntegerKey::Set(info, value)
vtkInformationIntegerKey::Get(info, defaultValue)
```

字符串 key：

```text
vtkInformationStringKey::Set(info, value)
vtkInformationStringKey::Get(info, defaultValue)
```

浮点向量 key：

```text
vtkInformationDoubleVectorKey::Set(info, values)
vtkInformationDoubleVectorKey::Get(info, output, defaultValue)
vtkInformationDoubleVectorKey::GetLength()
```

每个 key 还提供：

```text
GetValueType()
```

用于教学观察。

## vtkInformation 的变化

`vtkInformation` 原本已经有：

```text
IntegerValues
StringValues
ExtentValues
```

本阶段新增：

```text
DoubleVectorValues
```

底层仍然用 `std::map<std::string, ...>`，key 对象仍然规范化为：

```text
location::name
```

这保持了实现简单，同时让调用方开始使用类型化 key。

## 为什么 key 自己封装 Set/Get

如果调用方直接写：

```text
info.SetInteger(&key, value)
```

它仍然需要知道 key 对应的值类型。

类型化 key 可以把这种知识放到 key 类本身：

```text
updatePieceKey.Set(&info, 4)
spacingKey.Set(&info, spacing)
```

这更接近 VTK 的 information key 使用方式。

## 本阶段边界

本阶段刻意不做：

- 不实现 object key。
- 不实现 information vector key。
- 不实现 key 的静态全局单例。
- 不实现 request key 集合。
- 不做类型错误诊断。

这些内容留给后续 pipeline request 阶段。
