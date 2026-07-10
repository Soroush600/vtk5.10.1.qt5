# Stage 98 设计说明：Scene Serialization Lite

## 目标

Stage 98 加入 `vtkSceneDescription`，用一个极简文本文件保存 viewer 场景状态：

```text
数据文件名
actor 颜色
actor 平移
camera position
camera focal point
camera view up
camera view angle
camera parallel projection
camera parallel scale
camera clipping range
```

这个阶段不保存 `vtkPolyData` 几何数据，只保存“场景如何引用数据、如何显示数据”。

## 为什么需要这个阶段

前面的阶段已经有：

```text
reader factory
scene loader
camera bookmark
actor property
actor transform
```

但这些状态只存在于内存中。真实 viewer 通常需要保存一个工程或场景文件，让下次打开时恢复：

```text
加载哪个数据文件
actor 用什么颜色
actor 放在哪里
相机视角是什么
```

Stage 98 用最小文本格式表达这个思想，帮助区分数据文件和场景文件。

## 主要设计

`vtkSceneDescription` 是一个轻量值对象，提供：

```text
SetDataFileName()
GetDataFileName()
CaptureFrom(actor, camera)
ApplyTo(actor, camera)
Save(fileName)
Load(fileName)
```

保存格式是一行一个字段，例如：

```text
MiniVTKScene 1
data models/heart.obj
actor_color 0.2 0.4 0.8
actor_translation 1 2 3
camera_position 4 5 6
```

`CaptureFrom()` 从现有 actor 和 camera 中读取状态；`ApplyTo()` 把加载后的状态写回新的 actor 和 camera。

## 这样设计的好处

- 场景文件可手工阅读，便于教学。
- 数据文件路径和显示状态分离，概念清楚。
- 不依赖真实窗口和 OpenGL，测试稳定。
- 后续命令行 viewer 可以读取 scene 文件恢复视角和显示状态。

## 做了哪些简化

Stage 98 暂时不实现：

```text
多 actor 场景
完整 transform 矩阵
材质、光照、lookup table
reader 类型和 filter pipeline
复杂路径转义
JSON/XML 格式
版本迁移
```

当前只实现：

```text
单 actor 状态
单 camera 状态
数据文件名
actor 颜色
actor 平移
简单键值文本格式
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage98.cpp
```

再看源码：

```text
MiniVTK/vtkSceneDescription.h
MiniVTK/vtkActor.h
MiniVTK/vtkCamera.h
```

这一阶段的重点是理解：`vtkPolyDataWriter` 保存的是数据，`vtkSceneDescription` 保存的是 viewer 场景状态。二者职责不同。
