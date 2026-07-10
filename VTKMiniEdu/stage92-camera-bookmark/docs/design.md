# Stage 92 设计说明：Camera Bookmark

## 目标

Stage 92 加入 `vtkCameraBookmark`，用于保存和恢复一份相机状态。

保存内容包括：

```text
Position
FocalPoint
ViewUp
ViewAngle
ParallelProjection
ParallelScale
ClippingRange
```

这个阶段不改变相机矩阵计算，也不改变交互逻辑，只把“视角快照”这个概念提炼出来。

## 为什么需要这个阶段

前面的阶段已经让 `vtkCamera` 管理视角、投影和拾取射线。真实 viewer 通常还需要：

```text
保存当前视角
恢复默认视角
在几个视角之间切换
加载场景后回到用户保存的相机状态
```

如果这些状态散落在应用层，代码会直接依赖 `vtkCamera` 的每个字段。`vtkCameraBookmark` 把一组相机参数作为一个整体保存，便于后续 viewer 和应用壳复用。

## 主要设计

`vtkCameraBookmark` 是一个值对象，不继承 `vtkObject`，也不持有相机指针。

对外提供：

```text
void SaveFrom(const vtkCamera* camera)
void RestoreTo(vtkCamera* camera) const
```

保存时从 camera 读取当前状态；恢复时把书签里的状态写回目标 camera。

## 这样设计的好处

- 不参与引用计数，生命周期简单。
- 不持有相机指针，避免相机释放后的悬空引用。
- 可以在测试中直接验证，不需要窗口和 OpenGL。
- 后续可以自然扩展成多个书签、默认视角或场景文件中的相机段。

## 做了哪些简化

Stage 92 暂时不实现：

```text
书签命名
书签集合
插值动画
序列化到文件
和交互快捷键绑定
```

当前只实现：

```text
保存单个 camera 状态
恢复到指定 camera
忽略空 camera 指针
提供只读 getter 便于测试和调试
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage92.cpp
```

再看源码：

```text
MiniVTK/vtkCameraBookmark.h
MiniVTK/vtkCamera.h
```

这一阶段的重点是理解：相机不是只有位置，完整视角还包括投影模式、视角角度、平行投影比例和裁剪范围。
