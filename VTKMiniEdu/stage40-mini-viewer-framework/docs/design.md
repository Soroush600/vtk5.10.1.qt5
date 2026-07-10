# Stage 40 设计说明：Mini Viewer Framework

## 目标

Stage 40 把前面阶段积累的对象装配成一个最小查看器框架：

```text
vtkMiniViewer
```

它负责创建并连接：

```text
vtkRenderWindow
vtkRenderer
vtkInteractorStyleTrackballCamera
vtkOpenGLPolyDataMapper
vtkActor
vtkPolyDataReader
```

## 为什么需要这个阶段

前面每个 demo 都手动创建对象：

```text
reader/source
filter
mapper
actor
renderer
render window
interactor style
```

这有利于学习每个对象，但真实应用通常还需要一个更高层的“查看器骨架”，把常见装配固定下来。Stage 40 做一个最小版本，让用户能看到一个 VTK 风格应用的主干结构。

## 主要设计

### `vtkMiniViewer`

新增文件：

```text
MiniVTK/vtkMiniViewer.h
```

构造函数完成默认装配：

```text
Actor.SetMapper(Mapper)
Renderer.AddActor(Actor)
Style.SetRenderer(Renderer)
Window.AddRenderer(Renderer)
Window.SetInteractorStyle(Style)
Camera.SetParallelProjection(true)
```

提供访问入口：

```text
GetRenderWindow()
GetRenderer()
GetInteractorStyle()
GetActor()
GetMapper()
GetPolyDataReader()
```

提供高层方法：

```text
LoadPolyDataFile()
Create()
Render()
Start()
```

### 文件加载

`LoadPolyDataFile()` 使用 Stage 35 的教学格式 reader：

```text
PolyDataReader.SetFileName(path)
PolyDataReader.Update()
Mapper.SetInputConnection(PolyDataReader.GetOutputPort())
Renderer.ResetCamera()
```

当前只把 `.poly` 教学格式做成高层入口。STL/OBJ reader 仍然保留在 MiniVTK 中，后续可以扩展为按扩展名自动选择 reader。

## 这样设计的好处

- 展示一个 VTK 程序的完整主干。
- 保留底层对象访问入口，不隐藏学习路径。
- demo 可以使用 viewer 装配窗口和交互，只关注数据源。
- 测试可以不创建真实窗口，只检查对象图和 reader 到 mapper 的连接。
- 保持原生 Win32 OpenGL 独立窗口，不引入 Qt。

## 做了哪些简化

Stage 40 暂时不实现：

```text
自动识别 STL/OBJ/POLY 扩展名
命令行参数解析
菜单和工具栏
多文件加载
最近文件列表
完整错误提示
截图保存
相机书签
```

当前只实现：

```text
默认对象图装配
加载教学 .poly 文件
默认平行投影相机模式
Create/Render/Start 高层入口
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage40.cpp
Tests/viewer.poly
```

它验证：

```text
viewer 创建核心对象图
renderer 持有 viewer actor
LoadPolyDataFile() 能把 reader 输出接到 mapper
默认相机使用平行投影
```

再看源码：

```text
MiniVTK/vtkMiniViewer.h
Demo/main.cpp
```

最重要的调用链是：

```text
vtkMiniViewer viewer
viewer.LoadPolyDataFile(path)
viewer.Create(width, height, title)
viewer.Render()
viewer.Start()
```
