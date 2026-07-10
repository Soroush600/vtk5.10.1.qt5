# Stage 141 设计说明：Information Key

## 目标

Stage 141 加入 `vtkInformationKey`，把 `vtkInformation` 中的裸字符串 key 升级为 key 对象。

本阶段新增：

```text
vtkInformationKey
vtkInformation::SetInteger(key, value)
vtkInformation::GetInteger(key)
vtkInformation::SetString(key, value)
vtkInformation::GetString(key)
vtkInformation::SetExtent(key, extent)
vtkInformation::GetExtent(key)
vtkInformation::Has(key)
```

## 为什么需要 key 对象

前面阶段的 `vtkInformation` 使用字符串作为 key：

```text
info.SetInteger("UPDATE_PIECE_NUMBER", 0)
```

这种方式简单，但有几个问题：

1. key 没有归属位置，不知道来自哪个 pipeline 类。
2. 不同模块可能使用同名字符串，容易冲突。
3. key 只是文本，没有对象身份，不利于后续扩展类型系统。

Stage 141 引入 `vtkInformationKey`：

```text
vtkInformationKey("WHOLE_EXTENT", "vtkStreamingDemandDrivenPipeline")
```

它包含：

```text
Name
Location
FullName = Location + "::" + Name
```

## 当前存储策略

为了保持实现可读，本阶段没有重写 `vtkInformation` 的底层 map。

内部仍然使用字符串存储：

```text
std::map<std::string, int>
std::map<std::string, std::string>
std::map<std::string, std::array<int, 6>>
```

只是 key 对象会被规范化为：

```text
location::name
```

然后复用已有的字符串读写逻辑。

## 为什么这样设计

这样可以把迁移拆成两步：

1. Stage 141：先让调用方从字符串切换到 key 对象。
2. Stage 142：再加入不同类型的 key，例如 integer key、string key、vector key。

如果本阶段同时引入 key 对象、类型系统和新存储结构，学习负担会变重。

## 与真实 VTK 的关系

真实 VTK 的 `vtkInformationKey` 是 pipeline 信息系统的核心。

很多 pipeline 请求和数据范围都通过 key 表达，例如：

```text
WHOLE_EXTENT
UPDATE_EXTENT
UPDATE_PIECE_NUMBER
DATA_OBJECT
```

这些 key 不只是字符串，而是带有归属、类型和行为的对象。

MiniVTK 当前只提炼第一层：

```text
key = name + location
```

这为后续 request pipeline 和 typed information key 做准备。

## 本阶段边界

本阶段刻意不做：

- 不实现 `vtkInformationIntegerKey` 等具体 key 类型。
- 不改变 `vtkInformation` 的底层 map 结构。
- 不实现 key 的全局静态单例。
- 不实现 key 自己的 Set/Get 虚函数。
- 不实现 pipeline request key 集合。

这些内容留给后续 stage。
