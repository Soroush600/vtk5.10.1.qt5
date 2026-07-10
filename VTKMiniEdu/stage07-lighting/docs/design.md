# Stage 7 设计说明：Lighting

## 目标

Stage 7 在 Stage 6 的多 Actor 场景基础上，引入基础灯光。

新增核心类：

```text
vtkLight
```

Renderer 增加灯光管理能力：

```text
AddLight()
GetLight()
GetNumberOfLights()
```

渲染链路变成：

```text
vtkRenderer
  -> ApplyLights()
  -> 渲染 Actor 列表
```

## 为什么 VTK 需要这个概念

没有灯光时，3D 物体很难表现立体感。真实 VTK 中，Renderer 不只是保存 Actor，也保存影响整个场景的状态，例如：

```text
Camera
Light
Background
Render state
```

灯光不是某一个 Actor 的属性，而是场景级状态。多个 Actor 可以同时受同一组灯光影响，所以 Stage 7 把 Light 放在 Renderer 管理，而不是放进 Actor 或 Mapper。

分工变成：

```text
vtkLight    ：描述光源位置、颜色、强度
vtkRenderer ：管理灯光列表，并把灯光应用到 OpenGL
vtkActor    ：继续表示场景对象
vtkProperty ：继续表示对象外观
```

## 主要变化

### `vtkLight`

新增 `vtkLight.h`，保存：

```text
Position
Color
Intensity
```

支持接口：

```text
SetPosition()
GetPosition()
SetColor()
GetColor()
SetIntensity()
GetIntensity()
```

### `vtkRenderer`

Renderer 增加灯光列表：

```text
std::vector<vtkLight*> Lights
```

并提供：

```text
AddLight(vtkLight*)
GetLight(index)
GetNumberOfLights()
```

渲染时先调用：

```text
ApplyLights()
```

再遍历 Actor。

### OpenGL 映射

Stage 7 使用固定管线 OpenGL 光照：

```text
glEnable(GL_LIGHTING)
glEnable(GL_LIGHT0 + i)
glLightfv(..., GL_POSITION, ...)
glLightfv(..., GL_DIFFUSE, ...)
glLightfv(..., GL_SPECULAR, ...)
```

`vtkLight::Color * vtkLight::Intensity` 会转成 OpenGL diffuse/specular 光颜色。

## 这样设计的好处

- 灯光作为场景状态，由 Renderer 统一管理。
- Actor 不需要知道灯光存在，职责保持简单。
- Mapper 继续只负责几何绘制和对象属性转换。
- 后续加入多个灯光、默认灯光、相机头灯等概念时有明确扩展位置。
- 可以更清楚地理解 VTK 中 Renderer 为什么不只是 Actor 容器。

## 做了哪些简化

Stage 7 暂时不实现：

```text
方向光和点光源类型区分
聚光灯
HeadLight / CameraLight
灯光开关
灯光衰减
环境光
阴影
PBR
超过 8 个灯光的复杂策略
```

目前只使用 OpenGL 固定管线最多 8 个灯光：

```text
GL_LIGHT0 ... GL_LIGHT7
```

超出 8 个的灯光会被忽略。

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage07.cpp
```

再看：

```text
MiniVTK/vtkLight.h
MiniVTK/vtkRenderer.h
MiniVTK/vtkWin32OpenGLRenderWindow.h
Demo/main.cpp
```

最重要的调用链是：

```text
Demo/main.cpp
  -> vtkLight keyLight
  -> renderer.AddLight(&keyLight)
  -> vtkRenderer::Render()
  -> vtkRenderer::ApplyLights()
  -> glLightfv(...)
  -> 渲染 Actor
```

