# Stage 22 设计说明：OpenGL State Cache

## 目标

Stage 22 在 Stage 21 的 OpenGL mapper 拆层基础上，加入一个极简 OpenGL 状态缓存对象：

```text
vtkOpenGLState
```

它负责集中应用和缓存：

```text
颜色
polygon mode
line width
point size
```

## 为什么需要这个阶段

OpenGL 是状态机。前面阶段中，`vtkOpenGLPolyDataMapper` 每次渲染都会直接调用：

```text
glColor
glLineWidth
glPointSize
glPolygonMode
```

这有两个问题：

```text
OpenGL 状态设置散落在具体 mapper 内
重复设置相同状态，不容易观察和优化
```

真实 VTK 的 OpenGL 后端会集中管理大量 OpenGL 状态，避免不同 mapper、renderer、render pass 之间互相污染。Stage 22 只做一个很小的版本，让这个思想先变得可见。

## 主要设计

### `vtkOpenGLState`

新增文件：

```text
MiniVTK/vtkOpenGLState.h
```

它保存最近一次应用的状态：

```text
Color
Representation
LineWidth
PointSize
```

并提供：

```text
ApplyProperty(vtkProperty*)
Reset()
GetApplyCount()
```

`ApplyProperty()` 会比较传入 property 和缓存状态：

```text
如果状态没变，不重复调用 OpenGL
如果状态变化，更新缓存并调用 OpenGL
```

### `vtkOpenGLPolyDataMapper`

`vtkOpenGLPolyDataMapper` 不再直接设置 property 相关 OpenGL 状态，而是调用：

```text
this->State.ApplyProperty(property)
```

这样 mapper 仍然负责绘制几何体，但 OpenGL 状态管理被集中到 `vtkOpenGLState`。

## 这样设计的好处

- 让 OpenGL 状态机的封装方式更清楚。
- 为后续更多状态缓存打基础，例如 depth test、blend、program、VAO、VBO。
- Mapper 代码更聚焦于“如何绘制 PolyData”。
- 测试可以不创建 OpenGL 窗口，也能验证状态缓存逻辑。
- 对照真实 VTK 时，更容易理解为什么会有 OpenGL state 管理层。

## 做了哪些简化

Stage 22 暂时不实现：

```text
完整 OpenGL 状态表
depth test 缓存
blend 缓存
shader program 缓存
texture 绑定缓存
多 OpenGL context 状态隔离
状态栈 push/pop
```

当前只实现：

```text
Property 到 OpenGL 绘制状态的集中应用
相同状态不重复应用
Reset 后强制重新应用
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage22.cpp
```

它验证：

```text
第一次 ApplyProperty 会更新缓存
同一个 property 再次应用不会重复计数
property 改变后会重新应用
Reset 后下一次会强制应用
```

再看源码：

```text
MiniVTK/vtkOpenGLState.h
MiniVTK/vtkOpenGLPolyDataMapper.h
MiniVTK/vtkProperty.h
```

最重要的调用链是：

```text
vtkOpenGLPolyDataMapper::Render(property)
  -> State.ApplyProperty(property)
  -> 比较缓存状态
  -> 必要时调用 glColor/glLineWidth/glPointSize/glPolygonMode
  -> 绘制三角形
```
