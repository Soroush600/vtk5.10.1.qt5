# Stage 113 设计说明：Alpha Blend State

## 目标

Stage 113 在 `vtkOpenGLState` 中加入 alpha blend 状态缓存，并让 `vtkTranslucentPass` 在绘制半透明对象时切换 blend 状态。

这一阶段新增的核心能力是：

```text
vtkOpenGLState 缓存 GL_BLEND 开关
重复设置相同 blend 状态不会重复调用 OpenGL
启用 blend 时设置 SrcAlpha / OneMinusSrcAlpha
vtkTranslucentPass 先关闭 blend 绘制 opaque actor
vtkTranslucentPass 再打开 blend 绘制 translucent actor
透明段结束后恢复为 blend disabled
```

## 为什么这样设计

Stage 112 已经把 actor 分成 opaque 和 translucent 两组，但还没有真正触碰 OpenGL 透明渲染状态。

在 OpenGL 中，半透明对象通常需要：

```text
glEnable(GL_BLEND)
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)
```

如果每个 actor 自己直接操作 OpenGL 状态，状态切换会散落在 mapper、actor 和 pass 之间，后续很难阅读。Stage 113 把状态写入集中到 `vtkOpenGLState`，让 pass 只表达渲染策略：

```text
opaque section       -> blend off
translucent section  -> blend on
restore              -> blend off
```

## 主要接口

```text
vtkOpenGLState::SetBlendEnabled(enabled)
vtkOpenGLState::GetBlendEnabled()
vtkOpenGLState::GetBlendApplyCount()

vtkTranslucentPass::GetBlendApplyCount()
vtkTranslucentPass::GetLastBlendEnabled()
```

`GetBlendApplyCount()` 是教学和测试用接口，用来观察状态缓存是否生效。真实渲染代码不应该依赖这个计数。

## 状态缓存方式

`vtkOpenGLState` 为 blend 单独保存：

```text
BlendValid
BlendEnabled
BlendApplyCount
```

第一次写入会被视为有效 OpenGL 状态提交。之后如果目标状态没有变化，就直接返回，不重复调用 `glEnable` 或 `glDisable`。

这样做的好处是：

```text
减少重复 OpenGL 状态调用
让状态变化可测试
把 OpenGL 后端细节收束在一个类里
为后续 depth mask / cull face / blend func 扩展保留位置
```

## 和前一阶段的关系

Stage 112 的核心是分类：

```text
actor -> opaque list / translucent list
```

Stage 113 在这个分类结果上加入最小 OpenGL 状态：

```text
opaque list       -> blend disabled
translucent list  -> blend enabled
```

因此 stage113 仍然保留 stage112 的 actor 列表记录能力，但新增了 blend 状态生命周期。

## 目前没有做什么

```text
不按相机距离排序半透明 actor
不关闭 depth write
不实现 depth peeling
不实现 weighted blended OIT
不把 opacity 写进 shader alpha
不支持自定义 blend function
```

这些内容会在后续阶段继续拆开：

```text
stage114  depth peeling lite
stage115  render pass categories
```

## 测试方法

测试覆盖：

```text
新 vtkOpenGLState 默认记录为 blend disabled
第一次写入 blend disabled 会提交状态
重复写入相同 blend 状态会被缓存跳过
blend enabled / disabled 的切换会增加 apply count
vtkTranslucentPass 会执行关闭、打开、恢复三次 blend 状态写入
pass 结束后 blend 状态恢复为 disabled
stage112 的 opaque / translucent 分类行为继续保留
命令行解析能力继续保留
```

## 学习价值

这一阶段开始进入真实 VTK OpenGL 封装中很重要的一层：状态缓存。

学习重点是：

```text
OpenGL 是状态机
渲染 pass 决定需要什么状态
vtkOpenGLState 负责避免重复提交状态
mapper / actor 不应该到处散写全局状态
```

后续继续加入 depth、FBO、selection、透明合成时，都可以沿着这个思路理解 VTK 为什么要把 OpenGL API 包在自己的状态对象和 pass 对象后面。
