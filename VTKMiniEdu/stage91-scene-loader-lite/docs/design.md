# Stage 91 设计说明：Scene Loader Lite

## 目标

Stage 91 加入轻量 `vtkSceneLoader`，把“文件名 -> reader -> mapper -> renderer reset”这段应用层组装逻辑集中起来。

这个阶段不新增文件格式，也不改变 reader 的解析方式。它只负责把 Stage 90 的 `vtkReaderFactory` 用到一个更接近真实应用入口的位置。

## 为什么需要这个阶段

前面的代码已经具备这些零件：

```text
vtkReaderFactory
vtkPolyDataReader / vtkSTLReader / vtkOBJReader
vtkPolyDataMapper
vtkActor
vtkRenderer
```

如果每个 Demo 都自己写加载流程，应用层会反复关心这些细节：

```text
根据扩展名创建 reader
给具体 reader 设置 FileName
把 reader 的 output port 接到 mapper
更新 mapper
加载后重置相机
```

Stage 91 把这段流程收束到 `vtkSceneLoader`，让 Demo 和后续应用壳只需要表达“加载这个文件”。

## 主要设计

`vtkSceneLoader` 保存当前 reader：

```text
vtkPolyDataAlgorithm* Reader
```

对外提供：

```text
bool Load(const char* fileName, vtkPolyDataMapper* mapper, vtkRenderer* renderer)
vtkPolyDataAlgorithm* GetReader() const
```

`Load()` 的流程是：

```text
释放旧 reader
使用 vtkReaderFactory 创建新 reader
按具体 reader 类型设置 FileName
mapper->SetInputConnection(reader->GetOutputPort())
mapper->Update()
renderer->ResetCamera()
```

reader 保存在 loader 内部，是为了保证 mapper 的 input connection 指向的 producer 仍然活着。

## 这样设计的好处

- 应用层不用知道具体 reader 类型。
- reader 生命周期集中在 loader 里，避免 mapper 连接到已经释放的 producer。
- 加载流程可测试，不需要打开 Win32/OpenGL 窗口。
- 后续可以自然扩展到场景文件、命令行加载和 debug trace。

## 做了哪些简化

Stage 91 暂时不实现：

```text
多 actor 场景
材质和 transform 加载
场景文件格式
异步加载
reader 错误信息透传
加载进度 UI
```

当前只实现：

```text
单文件加载
单 mapper 连接
可选 renderer reset
未知扩展名返回 false
loader 持有当前 reader
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage91.cpp
```

再看源码：

```text
MiniVTK/vtkSceneLoader.h
MiniVTK/vtkReaderFactory.h
MiniVTK/vtkPolyDataMapper.h
```

这一阶段的重点是理解：文件解析、reader 选择、管线连接、相机重置可以拆成不同责任。`vtkSceneLoader` 只负责把这些责任串起来。
