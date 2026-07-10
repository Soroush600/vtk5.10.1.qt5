# Stage 110 设计说明：Selection Pass

## 目标

Stage 110 新增轻量 `vtkSelectionPass`，用 RGB 颜色编码对象 id，建立 hardware selection 的底层机制。

这一阶段新增的核心能力是：

```text
把整数 id 编码成 RGB
把 RGB 解码回整数 id
把编码颜色写入 offscreen target 的 color texture
从 vtkImageBuffer 指定像素读回 id
记录最近一次渲染的 selection id
```

本阶段仍然不真实绘制 Actor。它先用整张离屏图像填充同一个 id，说明 selection pass 的核心思想：渲染一张“不是给人看的颜色图”，而是给程序解码的 id 图。

## 为什么这样设计

VTK 的硬件选择通常不是用 CPU 射线逐个遍历所有几何，而是让 GPU 渲染一张特殊颜色图：

```text
每个对象或 cell 使用唯一颜色
读取鼠标位置像素
把颜色解码成对象 id
再映射回 actor / cell / point
```

Stage 110 只做第一步：id 和颜色之间的可逆映射，以及把 selection color 写入离屏目标。

## 主要接口

```text
vtkSelectionPass::EncodeIdToColor(id)
vtkSelectionPass::DecodeColorToId(r, g, b)
vtkSelectionPass::RenderIdToTarget(id, target)
vtkSelectionPass::ReadIdFromImage(image, x, y)
vtkSelectionPass::GetLastRenderedId()
vtkOffscreenRenderTarget::WriteColorImage(image)
```

编码规则是低 24 位整数拆成 RGB：

```text
R = id & 0xff
G = (id >> 8) & 0xff
B = (id >> 16) & 0xff
```

## 目前没有做什么

```text
不真实遍历 renderer / actor
不为每个 actor 分配 id
不为 cell / point 编码
不使用 depth buffer 判定遮挡
不处理多 renderer / viewport
不生成 vtkSelection 对象
```

这些内容会在后续阶段逐步补齐：

```text
stage111  hardware selector
stage163  hardware pick result
stage164  selection node
stage165  selection object
stage166  highlight mapper
```

## 测试方法

测试覆盖：

```text
id 1 编码成 RGB(1, 0, 0)
id 256 编码成 RGB(0, 1, 0)
RGB 能解码回 id
RenderIdToTarget() 能把整张离屏 color image 写成编码颜色
ReadIdFromImage() 能从像素读回 id
空 target、未分配 target、空 image 会被拒绝或返回 0
```

## 和真实 VTK 的对应关系

真实 VTK 的 hardware selector 会管理 selection pass、id 分配、像素读回和 selection result。Stage 110 只保留最底层的颜色编码：

```text
object id -> RGB color -> offscreen image -> decoded id
```

这个阶段的价值是让“选择”从抽象交互动作落到一条清楚的 OpenGL 数据通路。
