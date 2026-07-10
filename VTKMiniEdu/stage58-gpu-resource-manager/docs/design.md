# Stage 58 设计说明：GPU Resource Manager

## 目标

Stage 58 新增：

```text
vtkGPUResourceManager
```

它集中管理教学版 OpenGL 资源对象，例如 buffer 的上传时间和释放流程。

## 为什么需要这个阶段

前面阶段已经有：

```text
vtkOpenGLBufferObject
vtkOpenGLVertexArrayObject
vtkShaderProgram
vtkOpenGLPolyDataMapper
```

但资源更新时间大多由 mapper 自己判断。真实 VTK 的 OpenGL 后端会用更多资源对象和时间戳来避免重复创建、重复上传、忘记释放。

Stage 58 先做一个最小 manager，展示“资源注册 + MTime 判断 + 统一释放”的模式。

## 主要设计

新增文件：

```text
MiniVTK/vtkGPUResourceManager.h
```

核心接口：

```text
RegisterBuffer(name, buffer)
UploadBufferIfNeeded(name, values, tuples, components, sourceTime)
GetResourceBuildTime(name)
ReleaseAll()
GetReleaseCount()
```

### 时间戳策略

每个资源保存一个 build time：

```text
如果 buildTime >= sourceTime，跳过上传
否则调用 buffer->Upload(...) 并更新 buildTime
```

`vtkOpenGLBufferObject` 自己还会比较数据内容，如果数据相同，就不会增加 upload count。manager 负责“是否需要考虑更新”，buffer 负责“数据是否真的变化”。

## 这样设计的好处

- 把 GPU 资源生命周期从 mapper 中抽象出来。
- 让 MTime 驱动资源更新的机制更清楚。
- 提供统一 release 入口，便于模拟窗口销毁或上下文重建。
- 不直接依赖真实 OpenGL，测试稳定。

## 做了哪些简化

Stage 58 暂时不实现：

```text
VAO 管理
Shader 管理
OpenGL context id
资源引用计数
LRU 缓存
跨 mapper 共享资源
```

当前只实现：

```text
buffer 注册
按 sourceTime 判断上传
资源 build time 查询
统一 ReleaseAll()
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage58.cpp
```

再看源码：

```text
MiniVTK/vtkGPUResourceManager.h
MiniVTK/vtkOpenGLBufferObject.h
```

这一阶段的重点是理解 VTK 的 OpenGL 封装不仅是函数调用包装，还包括资源缓存和生命周期管理。
