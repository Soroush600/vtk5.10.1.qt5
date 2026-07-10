# Stage 90 设计说明：Reader Factory

## 目标

Stage 90 加入一个很小的 `vtkReaderFactory`，让应用层可以根据文件名扩展名创建合适的 polydata reader：

```text
.poly / .vtk -> vtkPolyDataReader
.stl        -> vtkSTLReader
.obj        -> vtkOBJReader
其他扩展名   -> 0
```

这个阶段不改变 reader 的读取逻辑，只把“选择哪个 reader”这件事从应用层抽出来。

## 为什么需要这个阶段

前面已经有了三个 reader：

```text
vtkPolyDataReader
vtkSTLReader
vtkOBJReader
```

如果 Demo 或应用入口直接写一串 `if extension == ...`，文件格式选择逻辑会散落在应用层。真实 VTK 中有很多对象工厂和按类型创建对象的机制，Stage 90 用一个最小版本展示这种思想：

```text
调用者只说明文件名
工厂负责判断格式
返回统一的 vtkPolyDataAlgorithm 指针
```

## 主要设计

`vtkReaderFactory` 是一个无状态工具类，只提供：

```text
static vtkPolyDataAlgorithm* CreateReader(const char* fileName)
```

返回值使用 `vtkPolyDataAlgorithm*`，因为三个 reader 都是 polydata pipeline source。这样应用层拿到 reader 后，可以继续使用统一的管线接口：

```text
reader->GetOutputPort()
mapper->SetInputConnection(...)
```

扩展名判断会先转成小写，所以 `.STL` 和 `.stl` 使用同一条路径。

## 这样设计的好处

- 应用层不再直接依赖具体 reader 的选择细节。
- 返回统一基类指针，保持 VTK 风格的 pipeline 连接方式。
- 工厂本身无状态，源码短，便于阅读和单独测试。
- 后续 `vtkSceneLoader` 或 `vtkMiniApplication` 可以复用这个入口。

## 做了哪些简化

Stage 90 暂时不实现：

```text
运行时注册 reader
插件式 reader
MIME 类型判断
文件内容探测
错误对象或 warning event
reader 自动设置 FileName
```

当前只实现：

```text
按文件扩展名选择 reader
大小写不敏感的扩展名比较
未知扩展名返回 0
reader 支持 IsA() 查询具体类型
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage90.cpp
```

再看源码：

```text
MiniVTK/vtkReaderFactory.h
MiniVTK/vtkPolyDataReader.h
MiniVTK/vtkSTLReader.h
MiniVTK/vtkOBJReader.h
```

这一阶段的重点是理解：reader factory 不负责读取文件，它只负责把“文件名对应哪种 reader”这个选择封装起来。
