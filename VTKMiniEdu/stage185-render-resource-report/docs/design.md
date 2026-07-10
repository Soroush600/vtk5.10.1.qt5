# Stage 185 设计说明：Render Resource Report

## 目标

Stage 185 加入一个渲染资源报告对象：

```text
vtkRenderResourceReport
```

它统计教学版 OpenGL 后端中的 buffer、VAO、texture、shader program 和 framebuffer 数量，并输出可读报告。

## 为什么这样设计

前面阶段已经逐步加入 VBO、VAO、shader、texture、FBO 和 GPU resource manager。阅读 OpenGL 封装时，除了看单个资源类，还需要能看到一帧或一个 viewer 当前持有多少类资源。

本阶段先做一个独立报告对象，不直接绑定真实 OpenGL 句柄，保持它适合单元测试和源码阅读。

## 新增类

新增：

```text
vtkRenderResourceReport
```

核心接口：

```text
SetBufferCount(count)
GetBufferCount()
SetVertexArrayCount(count)
GetVertexArrayCount()
SetTextureCount(count)
GetTextureCount()
SetShaderProgramCount(count)
GetShaderProgramCount()
SetFramebufferCount(count)
GetFramebufferCount()
GetTotalResourceCount()
BuildReport()
```

## 方法

内部保存五类资源数量：

```text
Buffers
VertexArrays
Textures
ShaderPrograms
Framebuffers
```

`GetTotalResourceCount()` 返回五类资源之和。

`BuildReport()` 输出：

```text
Buffers: 3
VertexArrays: 2
Textures: 4
ShaderPrograms: 5
Framebuffers: 1
Total: 15
```

## 这样做的好处

- 把 OpenGL 资源状态汇总成一个可读入口。
- 不依赖真实 OpenGL context，测试稳定。
- 为后续调试面板、资源泄漏检查和源码阅读指南做准备。
- 保持报告层和资源管理层分离。

## 测试覆盖

测试验证：

- 新报告初始总资源数为 0。
- 能设置并读取 buffer 和 texture 数量。
- 能统计五类资源总数。
- report 包含 `Buffers: 3`。
- report 包含 `ShaderPrograms: 5`。
- report 包含 `Total: 15`。

## 和前面阶段的关系

Stage 58 和 117：

```text
vtkGPUResourceManager -> 管理和释放 GPU 资源
```

Stage 185：

```text
vtkRenderResourceReport -> 输出 GPU 资源数量报告
```

后续可以把 manager 的实际状态填入 report，形成完整资源诊断工具。

## 本阶段边界

本阶段刻意不做：

- 不直接扫描 `vtkGPUResourceManager`。
- 不保存 OpenGL 句柄。
- 不检查资源泄漏。
- 不统计显存字节数。
- 不区分每个 renderer 或 mapper 的资源归属。

这些内容可以在后续 inspector 和 performance counter 阶段继续扩展。
