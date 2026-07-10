# Stage 195 设计说明：VTK Source Map

## 目标

Stage 195 加入一个源码映射表：

```text
vtkSourceMap
```

它把 MiniVTK 中的关键教学类映射到 VTK 5.10.1 的源码文件，帮助从精简实现回到真实 VTK 源码。

## 为什么这样设计

前面 194 个 stage 已经逐步建立了一个 MiniVTK 教学框架。继续学习时，关键问题会变成：

```text
MiniVTK 里的这个类，对应 VTK 5.10.1 源码中的哪个文件？
应该先读哪个模块？
这个类在真实 VTK 中承担什么角色？
```

本阶段把这些信息做成一个可查询的表，而不是只写在散落的说明文字里。

## 新增类

新增：

```text
vtkSourceMap
```

核心接口：

```text
GetNumberOfEntries()
HasClass(className)
GetModule(className)
GetHeaderPath(className)
GetImplementationPath(className)
GetRole(className)
GetNumberOfEntriesInModule(module)
BuildModuleSummary(module)
```

## 映射内容

当前覆盖三类核心源码：

```text
Common      -> vtkObjectBase, vtkObject
Filtering   -> vtkAlgorithm, vtkPolyData
Rendering   -> vtkRenderer, vtkRenderWindow, vtkActor, vtkPolyDataMapper,
               vtkOpenGLPolyDataMapper, vtkWin32OpenGLRenderWindow
```

路径采用相对 `VTK5.10.1` 源码根目录的形式，例如：

```text
Rendering/vtkRenderer.h
Rendering/vtkRenderer.cxx
```

## 方法

`vtkSourceMap` 内部保存一组 `Entry`：

```text
ClassName
Module
HeaderPath
ImplementationPath
Role
```

查询时按类名线性查找。这里没有使用复杂索引，因为条目数量很少，教学代码可读性比性能更重要。

## 这样做的好处

- 把 MiniVTK 和 VTK 5.10.1 原源码建立明确对应关系。
- 后续阅读指南可以引用同一份映射表。
- 测试能保证关键类路径不会漏掉。
- 角色说明使用中文，降低初读 VTK 源码的定位成本。
- 代码很小，适合作为源码阅读入口。

## 测试覆盖

测试验证：

- 映射表包含核心阅读条目。
- 能找到 `vtkRenderer`。
- 能查询类所属模块。
- 能查询头文件路径。
- 能查询实现文件路径。
- 能查询中文角色说明。
- 能统计模块内条目数量。
- 能生成模块摘要。
- 未知类会返回不存在。

## 和前面阶段的关系

前面 stage 构建的是 MiniVTK 自身能力：

```text
对象模型
数据模型
pipeline
rendering
OpenGL mapper
交互和调试工具
```

Stage 195 开始把这些能力映射回真实 VTK 5.10.1 源码，为后面几节源码阅读指南做准备。

## 本阶段边界

本阶段刻意不做：

- 不扫描磁盘自动生成映射。
- 不覆盖 VTK 所有类。
- 不解析 CMake 模块依赖。
- 不做 HTML 文档跳转。
- 不验证文件是否存在。

这些功能可以继续扩展，但当前阶段先保留最重要的阅读入口。
