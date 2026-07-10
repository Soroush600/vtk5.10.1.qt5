# Stage 116 设计说明：Shader Cache

## 目标

Stage 116 新增 `vtkShaderCache`，用 vertex shader 源码和 fragment shader 源码组成 key，避免同一组 shader 重复创建和编译。

这一阶段新增的核心能力是：

```text
根据 shader 源码生成稳定 key
第一次请求 shader program 时创建并 CompileAndLink
相同源码再次请求时复用已有 vtkShaderProgram
不同源码会创建新的 vtkShaderProgram
记录 cache hit / miss 次数
Clear() 释放缓存中的 program
```

## 为什么这样设计

前面阶段已经加入：

```text
vtkShaderProgram
shader replacement
uniform manager
mapper 内部 shader program
```

但如果每个 mapper 都独立编译同一份 shader，真实应用中会产生大量重复工作。VTK 的 OpenGL 后端会尽量复用相同配置下的 shader program。

Stage 116 先把这个思想提炼成一个很小的缓存对象：

```text
vertex source + fragment source -> vtkShaderProgram
```

这样可以先理解“shader program 也属于 GPU 资源管理的一部分”，后续再把它接入 mapper 或 render window 的资源生命周期。

## 主要接口

```text
vtkShaderCache::GetOrCreateProgram(vertexSource, fragmentSource)
vtkShaderCache::GetProgramKey(vertexSource, fragmentSource)
vtkShaderCache::GetNumberOfPrograms()
vtkShaderCache::GetHitCount()
vtkShaderCache::GetMissCount()
vtkShaderCache::Clear()
```

`GetOrCreateProgram()` 的行为是：

```text
key 存在     -> 返回已有 program，hit + 1
key 不存在   -> 创建 program，CompileAndLink，miss + 1
```

## key 的设计

教学版 key 使用：

```text
vertex 长度 + vertex 内容 + fragment 长度 + fragment 内容
```

这样可以避免简单字符串拼接带来的歧义。例如：

```text
"ab" + "c"
"a"  + "bc"
```

如果只直接拼接，可能得到相同字符串；加入长度后 key 更稳定。

## 和 mapper 的关系

本阶段暂时不改 `vtkOpenGLPolyDataMapper` 的 shader 创建路径。

原因是 stage116 只关注 shader cache 这个概念本身，不同时引入 mapper 资源所有权变化。后续阶段会继续整理：

```text
stage117  GPU resource lifecycle
stage118  mapper resource release
```

到那时可以再决定 shader cache 应该由 render window、renderer、mapper 还是资源管理器持有。

## 目前没有做什么

```text
不缓存 shader replacement 配置
不缓存 uniform 状态
不使用 OpenGL 真实 program handle
不做引用计数
不处理多 context
不处理 shader 编译错误日志
```

这些内容在真实 VTK 中都很重要，但不适合在一个教学 stage 中一次展开。

## 测试方法

测试覆盖：

```text
新 cache 初始为空
第一次请求 shader program 会创建并链接
相同 vertex/fragment 源码再次请求会返回同一对象
相同源码不会增加 program 数量
不同 fragment 源码会创建新 program
hit / miss 计数正确
相同源码生成稳定 key
不同源码生成不同 key
Clear() 会移除缓存 program
stage115 的 render pass 分类测试继续保留
```

## 学习价值

这一阶段的重点是理解 VTK 为什么要把 OpenGL 对象放进可管理的缓存和资源体系里。

可以重点观察：

```text
shader program 的创建成本高于普通 C++ 对象
相同 shader 配置应该复用
cache key 必须覆盖影响 shader 编译结果的输入
Clear() 是 GPU 资源生命周期的一部分
```

后续阅读真实 VTK OpenGL backend 时，可以用这个 stage 对照理解 shader cache、resource manager 和 mapper 之间的关系。
