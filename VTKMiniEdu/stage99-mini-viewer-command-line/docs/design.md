# Stage 99 设计说明：Mini Viewer Command Line

## 目标

Stage 99 增强 `vtkMiniApplication`，加入最小命令行配置能力：

```text
--input <file>       指定数据文件
--scene <file>       指定场景文件
--size <WxH>         指定窗口尺寸
--title <text>       指定窗口标题
--debug              打开 debug 标志
```

这个阶段的目标是把前面几个阶段串成应用入口，而不是实现完整命令行框架。

## 为什么需要这个阶段

前面已经有：

```text
vtkReaderFactory
vtkSceneLoader
vtkSceneDescription
vtkDebugLogger
vtkMiniApplication
```

但应用入口仍然主要靠 Demo 手写配置。真实 viewer 至少需要从启动参数里表达：

```text
打开哪个模型
是否恢复一个场景文件
窗口多大
标题是什么
是否打开调试
```

Stage 99 把这些配置集中到 `vtkMiniApplication`，让 Demo 更像一个真实可运行的小 viewer。

## 主要设计

`vtkMiniApplication` 新增：

```text
ParseCommandLine(argc, argv)
SetSceneFileName()
GetSceneFileName()
GetDebugEnabled()
ApplySceneFile()
```

解析 `--scene` 后，`ApplySceneFile()` 会：

```text
读取 vtkSceneDescription
应用 actor 颜色和平移
应用 camera 状态
把 scene 里的 data file name 写入 InputFileName
```

`Load()` 会优先应用 scene 文件，再用 `vtkMiniViewer::LoadDataFile()` 走 reader factory 和 scene loader。

## 这样设计的好处

- Demo 不必自己解析参数，应用配置集中在 application shell。
- 数据文件和场景文件都能通过同一个应用入口表达。
- scene 文件可以恢复 actor/camera 状态，再加载它引用的数据文件。
- 保持解析规则简单，源码容易读。

## 做了哪些简化

Stage 99 暂时不实现：

```text
短参数
帮助文本
参数转义
多个输入文件
复杂错误对象
自动打开日志文件
```

当前只实现：

```text
固定长参数
单 input 文件
单 scene 文件
窗口尺寸解析
窗口标题解析
debug flag
未知参数失败
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage99.cpp
```

再看源码：

```text
MiniVTK/vtkMiniApplication.h
MiniVTK/vtkMiniViewer.h
MiniVTK/vtkSceneDescription.h
MiniVTK/vtkSceneLoader.h
```

这一阶段的重点是理解：应用入口不应该知道所有 reader 和场景细节，它负责解析配置，然后把工作交给 scene description、scene loader 和 viewer。
