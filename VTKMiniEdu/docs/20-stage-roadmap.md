# MiniVTK 20 阶段学习路线

## 总目标

这个路线的目标不是复刻完整 VTK，而是做一个源码量足够小、可以逐阶段读懂的 MiniVTK 教学版本。

核心学习对象是：

```text
VTK 如何组织 3D 渲染对象
VTK 如何把数据对象交给 Mapper
Mapper 如何封装 OpenGL 调用
RenderWindow 如何封装原生窗口和 OpenGL context
Interactor 如何把平台事件变成相机操作
VTK 为什么需要 pipeline、ModifiedTime、Object、Observer、Factory 等机制
```

## 总设计原则

采用 **教学优先，保留 VTK 类名** 的策略：

```text
源码少 > 功能完整
链路清楚 > 架构通用
每阶段只新增一个主要概念
类名尽量接近 VTK
内部实现允许大幅简化
每个 stage 独立目录，不共享源码
```

每个 stage 都应包含：

```text
Demo/
MiniVTK/
Tests/
docs/
CMakeLists.txt
```

每个 stage 的文档至少回答：

```text
这个 stage 新增了什么？
为什么 VTK 需要这个概念？
这里做了哪些简化？
应该按什么顺序读源码？
```

## Stage 01: Static OpenGL

目录名：

```text
stage01-static-opengl
```

目标：

```text
显示一个程序生成的球体
```

新增/保留核心类：

```text
vtkSphereSource
vtkPolyData
vtkPolyDataMapper
vtkActor
vtkRenderer
vtkWin32OpenGLRenderWindow
```

学习重点：

```text
Source -> PolyData -> Mapper -> Actor -> Renderer -> RenderWindow -> OpenGL
```

不做：

```text
鼠标交互
文件读取
Qt
纹理
文字
对象工厂
pipeline 泛化
```

## Stage 02: Interactor

目录名：

```text
stage02-interactor
```

目标：

```text
支持鼠标左键旋转和滚轮缩放
```

新增核心类：

```text
vtkCamera
vtkInteractorStyleTrackballCamera
```

强化类：

```text
vtkRenderer
vtkWin32OpenGLRenderWindow
```

学习重点：

```text
Win32 消息 -> InteractorStyle -> Camera -> Render
```

不做：

```text
完整 vtkRenderWindowInteractor
observer 事件系统
多种 interactor style
键盘交互
```

## Stage 03: Camera Model

目录名：

```text
stage03-camera-model
```

目标：

```text
把简化相机改成更接近 VTK 的 position / focalPoint / viewUp 模型
```

新增/强化核心类：

```text
vtkCamera
vtkMath
```

学习重点：

```text
相机位置
焦点
view up
view direction
orbit
dolly
pan
gluLookAt 参数如何由 vtkCamera 生成
```

简化：

```text
不实现投影矩阵对象
不实现并行投影
不实现 clipping range 自动计算
不实现复杂相机 transform
```

## Stage 04: Actor Property

目录名：

```text
stage04-actor-property
```

目标：

```text
把颜色、显示模式等外观状态从 Actor 中拆出来
```

新增核心类：

```text
vtkProperty
```

强化类：

```text
vtkActor
vtkPolyDataMapper
```

支持能力：

```text
颜色
点大小
线宽
surface / wireframe / points 三种显示模式
```

学习重点：

```text
Actor 表示对象
Property 表示外观
Mapper 负责把 Property 转成 OpenGL 状态
```

简化：

```text
不做材质模型完整参数
不做纹理
不做透明排序
```

## Stage 05: Transform

目录名：

```text
stage05-transform
```

目标：

```text
Actor 支持平移、旋转、缩放
```

新增核心类：

```text
vtkMatrix4x4
vtkTransform
```

强化类：

```text
vtkActor
vtkPolyDataMapper
```

学习重点：

```text
对象坐标
世界坐标
模型矩阵
OpenGL model-view matrix
```

简化：

```text
只支持 4x4 矩阵
不做 transform pipeline
不做父子层级 transform
```

## Stage 06: Multiple Actors

目录名：

```text
stage06-multiple-actors
```

目标：

```text
一个 Renderer 中显示多个 Actor
```

强化类：

```text
vtkRenderer
vtkActor
vtkProperty
vtkTransform
```

学习重点：

```text
场景容器
多个 mapper/actor/property/transform 的组合
渲染顺序
每个 Actor 独立状态如何进入 OpenGL
```

简化：

```text
不做透明排序
不做渲染层
不做可见性裁剪
```

## Stage 07: Lighting

目录名：

```text
stage07-lighting
```

目标：

```text
加入基础灯光
```

新增核心类：

```text
vtkLight
vtkLightCollection
```

强化类：

```text
vtkRenderer
vtkProperty
```

学习重点：

```text
Renderer 管理 Light
Light 如何转成 OpenGL light state
Property 如何影响光照效果
```

简化：

```text
只支持一个或少量固定数量灯光
只支持方向光或点光源
不做阴影
不做 PBR
```

## Stage 08: PolyData Normals

目录名：

```text
stage08-polydata-normals
```

目标：

```text
从三角网格计算法线
```

新增核心类：

```text
vtkPolyDataNormals
vtkPointData
vtkCellData
vtkFloatArray
```

强化类：

```text
vtkPolyData
vtkPolyDataMapper
```

学习重点：

```text
filter 输入 polydata
filter 输出 polydata
面法线
点法线
Mapper 如何读取 attribute array
```

简化：

```text
只支持三角形
不做 feature angle
不做 split normals
不做复杂 attribute 系统
```

## Stage 09: Basic Pipeline

目录名：

```text
stage09-basic-pipeline
```

目标：

```text
引入简化版 VTK pipeline
```

新增核心类：

```text
vtkAlgorithm
vtkAlgorithmOutput
vtkPolyDataAlgorithm
```

强化类：

```text
vtkSphereSource
vtkPolyDataNormals
vtkPolyDataMapper
```

学习重点：

```text
SetInputConnection
GetOutputPort
Update
source/filter/mapper 的连接关系
```

简化：

```text
只支持一个输入和一个输出
只支持 vtkPolyData
不做 information object
不做 request/update extent
```

## Stage 10: Modified Time

目录名：

```text
stage10-modified-time
```

目标：

```text
加入 ModifiedTime，避免每次无条件重新计算
```

新增/强化核心类：

```text
vtkObject
vtkAlgorithm
vtkPolyDataMapper
```

学习重点：

```text
Modified()
GetMTime()
输入变化如何传递
什么时候需要重新 Update
```

简化：

```text
只做整数时间戳
不做完整 executive
不做多输入依赖图
```

## Stage 11: Object Base

目录名：

```text
stage11-object-base
```

目标：

```text
引入 VTK 风格对象生命周期
```

新增核心类：

```text
vtkObjectBase
vtkObject
```

学习重点：

```text
New()
Delete()
Register()
UnRegister()
引用计数
```

简化：

```text
不做线程安全引用计数
不做 debug leaks
不做完整 RTTI 宏系统
```

## Stage 12: Smart Pointer

目录名：

```text
stage12-smart-pointer
```

目标：

```text
用 vtkSmartPointer 管理 VTK 对象生命周期
```

新增核心类：

```text
vtkSmartPointer
vtkNew
```

学习重点：

```text
引用计数和智能指针如何配合
为什么 VTK 有自己的智能指针
如何减少手写 Delete()
```

简化：

```text
只支持常见构造/赋值
不做完整模板兼容
不做 weak pointer
```

## Stage 13: Object Factory Lite

目录名：

```text
stage13-object-factory-lite
```

目标：

```text
隐藏平台实现类
```

新增核心类：

```text
vtkObjectFactory
vtkRenderWindow
vtkOpenGLRenderWindow
vtkWin32OpenGLRenderWindow
```

学习重点：

```text
vtkRenderWindow::New()
为什么可以返回平台相关子类
接口类和实现类分离
```

简化：

```text
只注册一个 Win32 OpenGL backend
不做动态插件加载
不做多个 factory 优先级
```

## Stage 14: Command Observer

目录名：

```text
stage14-command-observer
```

目标：

```text
加入简化事件系统
```

新增核心类：

```text
vtkCommand
vtkCallbackCommand
```

强化类：

```text
vtkObject
vtkWin32OpenGLRenderWindow
vtkInteractorStyleTrackballCamera
```

学习重点：

```text
AddObserver
InvokeEvent
鼠标事件
RenderEvent
ModifiedEvent
```

简化：

```text
不做事件优先级
不做 abort flag
不做复杂 calldata 类型
```

## Stage 15: Picker

目录名：

```text
stage15-picker
```

目标：

```text
用世界空间射线选择 Actor
```

新增核心类：

```text
vtkPicker
vtkPropPicker
```

强化类：

```text
vtkActor
vtkRenderer
vtkCamera
```

学习重点：

```text
picker 如何遍历 Renderer 中的 Actor
actor bounds
射线和近似包围体相交
选择结果
交互系统如何使用 picker
```

简化：

```text
优先做射线和包围盒相交
不做精确三角形 picking
不做硬件 picking
```

## Stage 16: Bounding Box

目录名：

```text
stage16-bounding-box
```

目标：

```text
加入 bounds 计算
```

新增核心类：

```text
vtkBoundingBox
```

强化类：

```text
vtkPolyData
vtkActor
vtkRenderer
vtkCamera
```

学习重点：

```text
数据 bounds
actor bounds
scene bounds
picker 为什么需要 bounds
```

简化：

```text
不做精确变换后 bounds 优化
不做空数据复杂处理
```

## Stage 17: Reset Camera

目录名：

```text
stage17-reset-camera
```

目标：

```text
根据场景 bounds 自动摆放相机
```

新增核心类：

```text
vtkRenderer::ResetCamera()
```

学习重点：

```text
Renderer 如何汇总可见 Actor 的 bounds
相机焦点如何对准场景中心
相机距离如何根据 bounds 大小估算
ResetCamera 为什么依赖 bounds
```

简化：

```text
固定从 -Y 方向观察
固定 Z 轴为 ViewUp
不考虑窗口宽高比
不做完整裁剪范围计算
```

## Stage 18: Clipping Range

目录名：

```text
stage18-clipping-range
```

目标：

```text
把相机 near/far 裁剪范围传递给 OpenGL 投影矩阵
```

新增核心类：

```text
vtkCamera::SetClippingRange()
vtkCamera::GetClippingRange()
vtkRenderer::ResetCameraClippingRange()
```

学习重点：

```text
裁剪范围为什么属于 Camera
Renderer 如何根据 bounds 和相机方向估算 near/far
RenderWindow 如何把 Camera 状态翻译成 gluPerspective 参数
裁剪范围和深度缓冲精度的关系
```

简化：

```text
只做一个简化估算
不做真实 VTK 的复杂裁剪算法
不做用户自定义裁剪面
不做 ResetCameraClippingRange(bounds) 重载
```

## Stage 19: View Angle

目录名：

```text
stage19-view-angle
```

目标：

```text
把透视投影视角提炼到 vtkCamera
```

新增核心类：

```text
vtkCamera::SetViewAngle()
vtkCamera::GetViewAngle()
```

强化类：

```text
vtkRenderer
vtkWin32OpenGLRenderWindow
```

学习重点：

```text
ViewAngle 如何影响透视投影
ResetCamera 如何根据 ViewAngle 估算相机距离
RenderWindow 如何把 ViewAngle 传给 gluPerspective
```

简化：

```text
只实现垂直视角
不做水平视角换算
不做窗口宽高比对 ResetCamera 的完整修正
不做显式投影矩阵类
```

## Stage 20: Parallel Projection

目录名：

```text
stage20-parallel-projection
```

目标：

```text
加入最小版平行投影
```

新增/强化核心类：

```text
vtkCamera::SetParallelProjection()
vtkCamera::GetParallelProjection()
vtkCamera::SetParallelScale()
vtkCamera::GetParallelScale()
vtkWin32OpenGLRenderWindow
```

学习重点：

```text
透视投影和平行投影的区别
ParallelScale 如何决定平行投影视口高度
RenderWindow 如何在 gluPerspective 和 glOrtho 之间切换
Camera 状态如何封装 OpenGL 投影模式
```

简化：

```text
只支持固定 -Y 观察方向下的 scale 估算
不做任意相机方向的精确 view plane 尺寸
不做平行投影下的交互差异
不做显式投影矩阵对象
```

## 推荐实现顺序

优先完成前 8 个 stage：

```text
stage01-static-opengl
stage02-interactor
stage03-camera-model
stage04-actor-property
stage05-transform
stage06-multiple-actors
stage07-lighting
stage08-polydata-normals
```

这 8 个阶段最贴近“VTK 如何封装 OpenGL”。

之后完成 9 到 14：

```text
stage09-basic-pipeline
stage10-modified-time
stage11-object-base
stage12-smart-pointer
stage13-object-factory-lite
stage14-command-observer
```

这 6 个阶段解释 VTK 框架为什么会变复杂。

最后完成 15 到 20：

```text
stage15-picker
stage16-bounding-box
stage17-reset-camera
stage18-clipping-range
stage19-view-angle
stage20-parallel-projection
```

这 6 个阶段把拾取、bounds、相机自动摆放、裁剪范围、透视视角和平行投影串起来，让 MiniVTK 的相机和投影链路更接近真实 VTK 的使用方式。

## 后续延伸建议

如果继续做 21 到 40，建议把原来未实现的文件读写和现代 OpenGL 后端放到下一轮：

```text
stage21-render-backend-abstraction
stage22-opengl-state-cache
stage23-opengl-buffer-object
stage24-opengl-vertex-array-object
stage25-shader-program
stage26-modern-polydata-mapper
stage27-shader-lighting
stage28-gpu-resource-mtime
stage29-camera-matrix
stage30-render-pass-lite

stage31-data-array
stage32-point-data-cell-data
stage33-scalar-color-mapping
stage34-lookup-table
stage35-polydata-reader
stage36-stl-reader
stage37-obj-reader-lite
stage38-polydata-writer
stage39-selection-highlight
stage40-mini-viewer-framework
```
