# Stage 67 设计说明：Assembly Transform

## 目标

Stage 67 新增轻量 `vtkAssembly`：

```text
vtkAssembly : public vtkProp3D
```

它可以保存多个 `vtkProp3D` 子节点，并在 bounds 计算时把 assembly 自己的 transform 叠加到子节点 bounds 上。

## 为什么需要这个阶段

前面每个 actor 都是独立放在 renderer 里。真实 VTK 中，经常需要把多个三维对象组织成一组：

```text
一个机械部件由多个 actor 组成
一组标注对象一起移动
一个局部坐标系下挂多个子对象
```

`vtkAssembly` 的核心价值就是父子层级和变换累计。

## 主要设计

新增文件：

```text
MiniVTK/vtkAssembly.h
```

核心接口：

```text
AddPart(vtkProp3D*)
GetNumberOfParts()
GetPart(index)
GetBounds()
```

`GetBounds()` 的教学版流程：

```text
遍历子节点
取得子节点 bounds
用 assembly 自己的 transform 变换子 bounds 的 min/max
合并到 assembly bounds
```

## 这样设计的好处

- 展示 VTK 中“对象树”和“渲染对象列表”的区别。
- 复用 Stage 64 的 `vtkProp3D::GetTransform()`。
- 后续可以让 renderer 直接渲染 assembly。
- 为复杂场景中的父子变换、层级拾取和局部坐标系打基础。

## 做了哪些简化

Stage 67 暂时不实现：

```text
完整 Prop3D 虚函数体系
Assembly 渲染子节点
Assembly 拾取
旋转 bounds 的 8 个角点完整变换
RemovePart()
路径对象 vtkAssemblyPath
```

当前只实现：

```text
子节点列表
AddPart/GetPart
Actor 或 Assembly 子节点 bounds
父 transform 对子 bounds 的平移累计
```

## 推荐阅读顺序

先看测试：

```text
Tests/test_stage67.cpp
```

再看源码：

```text
MiniVTK/vtkAssembly.h
MiniVTK/vtkProp3D.h
MiniVTK/vtkActor.h
```

这一阶段的重点是理解：assembly 本身不一定直接拥有几何数据，它通过组织子 prop 形成一个可整体移动的三维对象组。
