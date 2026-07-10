# Stage 96 设计说明：Object Debug Name

## 目标

Stage 96 给 `vtkObject` 加入一个可选的 debug name：

```text
SetDebugName()
GetDebugName()
```

同时让 Stage 95 的 `vtkPipelineGraphDumper` 在 node 行里输出对象名：

```text
node0 name=filter.normals outputs=1 inputs=1
node1 name=source.sphere outputs=1 inputs=0
```

这个阶段不改变对象身份、引用计数或 pipeline 执行，只提高调试输出的可读性。

## 为什么需要这个阶段

Stage 95 已经能输出 pipeline 图，但只有 `node0`、`node1` 这样的编号。编号适合测试，却不适合人工阅读。真实调试中，开发者通常需要快速看出：

```text
哪个 source 是读入模型
哪个 filter 是法线计算
哪个 mapper 或 actor 对应当前场景对象
```

Stage 96 把“给对象起一个调试用名字”放到 `vtkObject` 层，后续 logger、引用计数 trace、场景序列化都可以复用。

## 主要设计

`vtkObject` 新增一个字符串字段：

```text
std::string DebugName
```

对外提供：

```text
void SetDebugName(const char* name)
std::string GetDebugName() const
```

传入空指针时清空名称。名称变化会调用 `Modified()`，因为它是对象状态的一部分。

`vtkPipelineGraphDumper` 在输出 node 时读取：

```text
node->GetDebugName()
```

## 这样设计的好处

- 所有继承 `vtkObject` 的类自动获得调试名能力。
- graph dump 不再只能依赖 node 编号，人工阅读更直接。
- debug name 不参与 `IsA()`、指针比较或对象生命周期，语义清晰。
- 为后续引用计数 trace 和应用级日志打基础。

## 做了哪些简化

Stage 96 暂时不实现：

```text
自动生成唯一名称
全局对象注册表
名称查找对象
名称冲突检查
类名自动输出
```

当前只实现：

```text
手动设置 debug name
手动清空 debug name
graph dump 输出 name 字段
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage96.cpp
```

再看源码：

```text
MiniVTK/vtkObject.h
MiniVTK/vtkPipelineGraphDumper.h
```

这一阶段的重点是理解：debug name 是调试辅助信息，不是对象身份。对象身份仍然由指针、引用计数和类型系统决定。
