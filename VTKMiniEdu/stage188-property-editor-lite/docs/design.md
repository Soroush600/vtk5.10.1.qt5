# Stage 188 设计说明：Property Editor Lite

## 目标

Stage 188 加入一个轻量属性编辑器：

```text
vtkPropertyEditorLite
```

它保存一组待编辑参数，并一次性应用到目标 `vtkProperty`，包括颜色、线宽、点大小和显示模式。

## 为什么这样设计

真实 VTK 应用里经常需要运行时修改 actor 的显示属性。完整属性面板会涉及 UI、事件、选中对象和即时刷新。本阶段只保留最核心的编辑逻辑：

```text
编辑器缓存值 -> Apply() -> vtkProperty
```

这样可以先看清楚属性编辑和渲染属性对象之间的边界。

## 新增类

新增：

```text
vtkPropertyEditorLite
```

核心接口：

```text
SetProperty(property)
GetProperty()
SetColor(r, g, b)
SetLineWidth(value)
SetPointSize(value)
SetRepresentation(representation)
Apply()
```

## 方法

内部保存：

```text
vtkProperty* Property
Color
LineWidth
PointSize
Representation
```

`Apply()` 会把缓存值写入目标 property。如果没有目标 property，则返回 `false`。

显示模式不直接修改 `vtkProperty` 内部字段，而是分派到已有方法：

```text
SetRepresentationToSurface()
SetRepresentationToWireframe()
SetRepresentationToPoints()
```

## 这样做的好处

- 不修改已有 `vtkProperty`。
- 把 UI/命令层的编辑状态和渲染属性对象分开。
- 为后续 console command 和 viewer 控制面板做准备。
- 测试可以直接验证属性写入结果。

## 测试覆盖

测试验证：

- 没有关联 property 时 `Apply()` 失败。
- 能保存目标 property 指针。
- 能应用颜色。
- 能应用线宽。
- 能应用点大小。
- 能应用 wireframe 显示模式。

## 和前面阶段的关系

Stage 4：

```text
vtkProperty -> 保存颜色、线宽、点大小和显示模式
```

Stage 188：

```text
vtkPropertyEditorLite -> 运行时编辑 vtkProperty
```

后续 stage 可以把文本命令或面板控件接入这个 editor。

## 本阶段边界

本阶段刻意不做：

- 不做 GUI 控件。
- 不自动刷新 render window。
- 不处理 actor 选择。
- 不做 undo/redo。
- 不编辑 opacity。

这些内容可以在后续 mini console 和 viewer 工具阶段继续扩展。
