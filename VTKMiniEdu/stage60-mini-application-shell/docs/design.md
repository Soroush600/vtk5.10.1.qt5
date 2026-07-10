# Stage 60 设计说明：Mini Application Shell

## 目标

Stage 60 新增一个最小应用壳：

```text
vtkMiniApplication
```

它把 viewer、窗口配置、输入文件和 debug logger 收束成一个高层入口。

## 为什么需要这个阶段

Stage 40 已经有 `vtkMiniViewer`，它负责装配 VTK 对象图。Stage 41-59 又继续加入 render state、坐标转换、widget、filter、GPU 资源管理和 logger。

到 Stage 60，需要一个更接近真实应用的外层壳：

```text
配置窗口
配置输入文件
加载数据
创建窗口
运行渲染循环
记录调试日志
```

这不是为了隐藏 VTK 对象，而是为了给完整 MiniVTK 程序提供一个清晰入口。

## 主要设计

新增文件：

```text
MiniVTK/vtkMiniApplication.h
```

核心成员：

```text
vtkMiniViewer Viewer
vtkDebugLogger Logger
WindowWidth / WindowHeight
WindowTitle
InputFileName
```

核心接口：

```text
SetWindowSize()
SetWindowTitle()
SetInputFileName()
Load()
Create()
Run()
GetViewer()
GetLogger()
```

## 这样设计的好处

- 把 41-60 阶段形成的机制收束成一个应用级入口。
- 测试可以只验证配置和加载，不需要启动真实窗口。
- logger 能记录 application 层流程，便于学习调用顺序。
- 保留 `GetViewer()`，学习者仍然可以进入底层对象图。

## 做了哪些简化

Stage 60 暂时不实现：

```text
命令行参数解析
多格式自动 reader
菜单/工具栏
异常和错误码体系
应用配置文件
跨平台 main 函数
```

当前只实现：

```text
窗口标题和尺寸配置
输入文件配置
加载 .poly 文件
Create/Run 高层入口
Application 分类日志
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage60.cpp
```

再看源码：

```text
MiniVTK/vtkMiniApplication.h
MiniVTK/vtkMiniViewer.h
Demo/main.cpp
```

这一阶段的重点是理解：MiniVTK 的底层对象已经足够组成一个小应用，应用壳只负责组织流程，不替代 renderer、mapper、actor 等核心对象。
