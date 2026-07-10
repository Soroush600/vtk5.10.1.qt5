# Stage 103 设计说明：Shader Replacement Lite

## 目标

Stage 103 加入轻量 shader replacement 机制，模拟 VTK OpenGL 后端在默认 shader 模板中插入或替换代码片段的做法。

这一阶段新增的核心能力是：

```text
在 shader source 中保留 //VTK::XXX::Impl 这类标记
保存 replacement 规则
CompileAndLink() 时生成 compiled shader source
支持插入到标记前，也支持替换整个标记
mapper 提供 AddVertexShaderReplacement / AddFragmentShaderReplacement 便捷入口
```

它仍然是教学版，不做真正 GLSL 编译错误分析，只关注 VTK 风格 shader 模板扩展点。

## 为什么这样设计

真实 VTK 的 OpenGL mapper 不会把所有 shader 写死。它通常先生成一份默认 shader 模板，模板中包含一批替换点，例如：

```text
//VTK::Position::Impl
//VTK::Color::Impl
//VTK::Normal::Impl
//VTK::Light::Impl
```

后续不同功能可以在这些位置插入代码：

```text
标量着色插入颜色计算
纹理映射插入 sampler 采样
光照插入法线和光源计算
选择 pass 插入对象 id 输出
```

如果没有 replacement 机制，后续每加一个功能都要重写整段 shader。这样会让 mapper 很快变成难读的大字符串。Stage 103 先把“默认模板 + 局部替换”的方法抽出来。

## 主要接口

```text
vtkShaderProgram::AddShaderReplacement(type, original, replacement, replaceAll)
vtkShaderProgram::GetNumberOfShaderReplacements()
vtkShaderProgram::GetCompiledVertexShaderSource()
vtkShaderProgram::GetCompiledFragmentShaderSource()
vtkOpenGLPolyDataMapper::AddVertexShaderReplacement()
vtkOpenGLPolyDataMapper::AddFragmentShaderReplacement()
```

`replaceAll = false` 时，replacement 会插入到标记前，原始标记保留：

```text
replacement
//VTK::Color::Impl
```

`replaceAll = true` 时，replacement 会替换掉标记本身：

```text
replacement
```

## Mapper 默认 shader 的变化

Stage 103 在默认 shader 里显式放入两个教学替换点：

```text
//VTK::Position::Impl
//VTK::Color::Impl
```

这样后续阶段可以在不重写完整 shader 的情况下增加：

```text
纹理采样
uniform manager
selection color 输出
透明渲染分支
调试可视化片段
```

## 目前没有做什么

本阶段没有引入完整 shader 系统：

```text
不解析 GLSL
不检查 replacement 代码语法
不处理多个 shader pass 的组合
不区分 declaration / implementation / output 多类替换点
不做 shader cache
```

这些会留给后续阶段，例如 `stage104-uniform-manager` 和 `stage116-shader-cache`。

## 测试方法

测试覆盖两层：

```text
vtkShaderProgram 可以保存 replacement 规则
CompileAndLink() 后生成 compiled vertex / fragment source
插入模式保留原始标记
替换模式移除原始标记
vtkOpenGLPolyDataMapper 可以把 fragment replacement 转交给 shader program
stage102 的 texture coordinate buffer 路径继续可用
```

## 和真实 VTK 的对应关系

```text
vtkShaderProgram
vtkOpenGLShaderCache
vtkOpenGLPolyDataMapper 中的 shader replacement
//VTK::...::Dec / //VTK::...::Impl 这类 shader 模板标记
```

Stage 103 的关键不是 shader 功能变强，而是让 OpenGL 后端的 shader 组织方式从“整段字符串写死”进化为“模板 + 替换点”。
