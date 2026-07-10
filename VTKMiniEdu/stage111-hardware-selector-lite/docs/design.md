# Stage 111 设计说明：Hardware Selector Lite

## 目标

Stage 111 新增轻量 `vtkHardwareSelector`，把 selection pass、离屏目标和像素解码收束成一个选择器对象。

这一阶段新增的核心能力是：

```text
保存选择区域
分配离屏 selection buffer
调用 vtkSelectionPass 渲染 id
读取 selection image
按像素解码 selected id
保存 selected id 和 selected x/y
统一释放选择资源
```

## 为什么这样设计

`stage110-selection-pass` 只说明了 id 和颜色之间如何编码，但应用层真正需要的是更高一层对象：

```text
指定屏幕区域
准备选择缓冲
执行选择 pass
读取选择图像
根据鼠标位置得到 id
```

真实 VTK 中的 hardware selector 负责把这些步骤组织起来。Stage 111 做一个很小的版本，先让这个工作流可测试。

## 主要接口

```text
vtkHardwareSelector::SetArea(x0, y0, width, height)
vtkHardwareSelector::PrepareSelectionBuffer()
vtkHardwareSelector::RenderId(id)
vtkHardwareSelector::SelectPixel(x, y)
vtkHardwareSelector::ReleaseGraphicsResources()
vtkHardwareSelector::IsAllocated()
vtkHardwareSelector::GetSelectionImage()
vtkHardwareSelector::GetSelectedId()
vtkHardwareSelector::GetSelectedX()
vtkHardwareSelector::GetSelectedY()
```

`RenderId(id)` 目前仍然是教学简化：它把整张 selection image 填成同一个 id。后续可以扩展为不同 actor / cell / point 使用不同 id。

## 目前没有做什么

```text
不遍历 renderer 中的 prop
不建立 actor id 表
不生成 vtkSelection
不处理 cell id / point id
不处理多 renderer viewport
不处理 depth 遮挡和透明选择
```

这些内容会在后续阶段继续拆分：

```text
stage163  hardware pick result
stage164  selection node
stage165  selection object
stage166  highlight mapper
```

## 测试方法

测试覆盖：

```text
新 selector 未分配且 selected id 为 0
合法 area 可以保存宽高
PrepareSelectionBuffer() 会分配 offscreen target
RenderId() 会生成 selection image
SelectPixel() 能从像素解码 id
越界像素会被拒绝并清空选择
ReleaseGraphicsResources() 会释放 target 和 image
非法 area / 未分配 selector 不允许选择
```

## 和真实 VTK 的对应关系

真实 VTK 的 hardware selector 会把 render pass、id 分配、像素读取、选择结果对象串起来。Stage 111 的缩小链路是：

```text
selection area -> offscreen target -> selection pass -> image -> selected id
```

它的价值是把 selection pass 从底层颜色编码推进到一个可以被 interactor / picker 调用的选择器对象。
