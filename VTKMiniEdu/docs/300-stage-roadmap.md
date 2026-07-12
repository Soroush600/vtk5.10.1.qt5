# MiniVTK 300 阶段学习路线

## 定位

`stage01-200` 已经把 MiniVTK 从最小 Win32 OpenGL 窗口推进到一个教学型 VTK 缩小模型：

```text
原生 3D 窗口
Renderer / Actor / Mapper / RenderPass
OpenGL state / buffer / shader / framebuffer / selection
PolyData / ImageData / StructuredGrid / UnstructuredGrid
Algorithm / Executive / Request / Information
Interactor / Picker / Widget / Inspector
源码阅读 guide / architecture book / final overview
```

如果继续推进到 `stage300`，第三卷不应该继续简单堆功能，而应该转向：

```text
用 MiniVTK 作为显微镜，把 VTK 5.10.1 的对象模型、pipeline、数据模型、
OpenGL 后端、交互系统拆成可运行、可测试、可讲解的小切片。
```

到 `stage300`，MiniVTK 的目标不是变成完整 VTK，而是成为一个“可运行、可调试、可对照 VTK 5.10.1 源码阅读”的教学型 3D 框架。

## 设计原则

继续保持现有约束：

```text
源码少 > 功能完整
每个 stage 只新增一个主要概念
每个 stage 独立目录，不共享源码
文档统一使用中文
Demo / Tests / docs / PPT 都随 stage 保持独立
类名、文件名、职责边界尽量贴近 VTK
内部实现允许为了教学目的大幅简化
```

第三卷的重点从“能做什么”转向“为什么 VTK 源码这样组织”：

```text
少量补充功能
更多源码对照
更多调试视图
更多教学案例
更多从 MiniVTK 反读 VTK 的路径
```

## 总体分段

```text
stage201-220  VTK 源码对照阅读强化
stage221-240  小型 OpenGL 渲染后端成熟化
stage241-260  数据模型深化
stage261-280  可视化算法小闭环
stage281-300  教学工具、工程化和课程化收束
```

当前进度：

```text
stage201-300  已落地：每个阶段包含独立 MiniVTK 源码、Demo、Tests、中文 design.md 和中文 stage-ppt.html。
```

推荐实施优先级：

```text
第一优先级：stage201-220  源码对照阅读
第二优先级：stage221-240  OpenGL 后端成熟化
第三优先级：stage261-280  可视化算法小闭环
第四优先级：stage241-260  数据模型深化
第五优先级：stage281-300  教学工具和工程化收束
```

原因是本项目最初目标是学习 VTK 对 OpenGL 的封装方法。第三卷首先应该提高“从 MiniVTK 定位真实 VTK 源码”的能力，再继续补充渲染、数据和算法。

## Stage 201-220：VTK 源码对照阅读强化

这一段不以新增复杂功能为主，而是让每个核心 MiniVTK 概念都能反向定位到 VTK 5.10.1 的真实源码。

- `stage201-vtk-object-source-reading`：对照阅读 `vtkObject`、`vtkObjectBase`、`vtkTypeMacro` 和对象创建路径。
- `stage202-reference-count-source-reading`：对照阅读引用计数、`Register()`、`UnRegister()`、`Delete()` 和 debug leaks 思路。
- `stage203-command-observer-source-reading`：对照阅读 `vtkCommand`、observer 列表、事件触发和 callback 分发。
- `stage204-information-source-reading`：对照阅读 `vtkInformation`、`vtkInformationKey` 和 key-value 元信息机制。
- `stage205-executive-source-reading`：对照阅读 `vtkExecutive` 的调度入口和算法执行边界。
- `stage206-algorithm-port-source-reading`：对照阅读 `vtkAlgorithm`、input/output port、connection 和 `vtkAlgorithmOutput`。
- `stage207-polydata-source-reading`：对照阅读 `vtkPolyData` 的 points、verts、lines、polys、strips 和 attribute 入口。
- `stage208-cell-array-source-reading`：对照阅读 VTK 5.10.1 旧版 `vtkCellArray` 存储结构。
- `stage209-data-array-source-reading`：对照阅读 `vtkDataArray`、具体数组类型和 tuple/component 访问。
- `stage210-mapper-source-reading`：对照阅读 `vtkMapper`、`vtkPolyDataMapper` 和 mapper 输入数据路径。
- `stage211-actor-property-source-reading`：对照阅读 `vtkActor`、`vtkProp3D`、`vtkProperty` 的状态传递。
- `stage212-renderer-source-reading`：对照阅读 `vtkRenderer` 的 view prop 遍历、相机、灯光和 render 入口。
- `stage213-render-window-source-reading`：对照阅读 `vtkRenderWindow`、`vtkOpenGLRenderWindow` 和平台窗口边界。
- `stage214-interactor-source-reading`：对照阅读 `vtkRenderWindowInteractor` 的事件循环和平台事件转发。
- `stage215-interactor-style-source-reading`：对照阅读 `vtkInteractorStyle`、TrackballCamera 和交互动作分发。
- `stage216-picker-source-reading`：对照阅读 `vtkPicker`、`vtkPropPicker`、`vtkCellPicker` 的拾取职责差异。
- `stage217-opengl-polydata-mapper-source-reading`：对照阅读 `vtkOpenGLPolyDataMapper` 的 buffer、shader 和绘制准备路径。
- `stage218-shader-program-source-reading`：对照阅读 VTK OpenGL shader program、shader cache 和 shader replacement 入口。
- `stage219-framebuffer-source-reading`：对照阅读 framebuffer object、selection pass、offscreen render 的源码入口。
- `stage220-source-reading-overview`：总结从 Demo 调用定位真实 VTK 类、文件和调用链的方法。

完成后，MiniVTK 的价值会从“简化实现”升级为“真实 VTK 源码导航器”。

## Stage 221-240：小型 OpenGL 渲染后端成熟化

这一段继续深化 OpenGL 封装，让 MiniVTK 后端更像一个小型 rendering backend。

- `stage221-opengl-capability-query`：查询 OpenGL version、vendor、renderer 和关键 capability。
- `stage222-opengl-extension-loader-lite`：加入轻量 extension loader，集中管理函数指针和能力开关。
- `stage223-shader-attribute-binding`：让 shader attribute location、buffer layout 和 VAO 绑定关系更明确。
- `stage224-uniform-block-lite`：加入教学版 uniform block，把相机矩阵和全局渲染状态成组传入 shader。
- `stage225-texture-unit-manager`：管理 texture unit 分配、绑定和释放，避免 mapper 分散处理纹理槽。
- `stage226-sampler-state`：加入 sampler state，表达 wrap、filter 等 texture sampling 状态。
- `stage227-render-state-stack`：加入 render state stack，支持 pass 进入/退出时保存和恢复关键 OpenGL 状态。
- `stage228-depth-stencil-state`：补充 depth func、depth write、stencil enable 和 stencil op 的状态封装。
- `stage229-blend-equation-state`：补充 blend equation、blend func 和 premultiplied alpha 的教学入口。
- `stage230-polygon-offset-state`：加入 polygon offset，用于线框覆盖、选择高亮和深度冲突案例。
- `stage231-line-point-raster-state`：集中管理 line width、point size 和 point sprite 相关状态。
- `stage232-gpu-resource-ownership`：明确 buffer、texture、shader、FBO 的所有权、共享和释放边界。
- `stage233-gpu-memory-estimate`：估算 GPU 资源占用，输出 buffer、texture 和 framebuffer 的近似内存。
- `stage234-mapper-rebuild-decision`：提炼 mapper rebuild 判断，把数据、属性、shader、state 变化分开处理。
- `stage235-shader-rebuild-decision`：提炼 shader rebuild 判断，区分 uniform 更新和 shader source 变化。
- `stage236-multi-pass-render-target`：支持多 pass 共用或切换 render target。
- `stage237-color-attachment-manager`：管理多个 color attachment，为 selection、debug、后处理做铺垫。
- `stage238-depth-attachment-manager`：管理 depth renderbuffer / depth texture 的选择和生命周期。
- `stage239-offscreen-picking-framebuffer`：把硬件拾取用 framebuffer 从普通 offscreen render 中拆出来。
- `stage240-render-backend-overview`：总结状态、资源、shader、target、pass 五类后端对象的关系。

完成后，MiniVTK 的 OpenGL 封装会更适合对照 `Rendering/OpenGL` 中的真实后端代码。

## Stage 241-260：数据模型深化

这一段补足 VTK 数据对象中最值得学习的结构语义。

- `stage241-points-object`：提炼 `vtkPoints`，把点坐标数组从具体数据集中独立出来。
- `stage242-cell-array-compressed-storage`：实现更接近 VTK 旧版语义的 cell offset/connectivity 存储解释。
- `stage243-id-type-array`：加入 `vtkIdTypeArray`，解释 id 数组为什么不同于普通 int array。
- `stage244-attribute-interpolation`：加入属性插值工具，服务 contour、clip、probe 等 filter。
- `stage245-point-data-to-cell-data`：实现 point data 转 cell data 的简化 filter。
- `stage246-cell-data-to-point-data`：实现 cell data 转 point data 的简化 filter。
- `stage247-normals-filter-complete-lite`：强化 normals filter，支持 cell normals、point normals 和一致开关。
- `stage248-triangle-strip`：加入 triangle strip cell，并让 mapper 展开为三角形。
- `stage249-polyline-rendering-improved`：改进 polyline 绘制和长度计算。
- `stage250-polygon-triangulation-lite`：加入简单多边形三角化，解释 polygon 到 triangle 的转换边界。
- `stage251-dataset-traversal-api`：加入统一数据集遍历 API，屏蔽具体数据集类型。
- `stage252-cell-iterator`：加入 cell iterator，统一访问 polydata 和 unstructured grid 的 cell。
- `stage253-point-iterator`：加入 point iterator，统一遍历点坐标和点属性。
- `stage254-bounds-invalidation-rules`：强化 bounds 缓存失效规则，区分 points、cells、transform 和属性变化。
- `stage255-shallow-copy-object-graph`：用对象图说明 shallow copy 的共享边界。
- `stage256-deep-copy-object-graph`：用对象图说明 deep copy 的克隆边界。
- `stage257-data-object-modified-propagation`：解释 data object 修改如何影响 algorithm、mapper 和 renderer。
- `stage258-dataset-memory-report`：输出数据集点、cell、attribute 的内存占用摘要。
- `stage259-dataset-debug-dump`：输出数据集结构化调试文本，辅助对照 VTK 数据对象。
- `stage260-data-model-overview`：总结 DataObject、DataSet、Points、Cells、Attributes 和 Copy 语义。

完成后，MiniVTK 会更适合解释 VTK 为什么不是一个简单 mesh 类，而是一套 dataset + attributes + cells 的系统。

## Stage 261-280：可视化算法小闭环

这一段增加一批经典但简化的 VTK filter，让 pipeline 不只是能连接，而是真的能处理数据。

- `stage261-threshold-filter`：加入 threshold filter，按点/单元标量保留部分 cell。
- `stage262-mask-points-filter`：加入 mask points filter，按步长或数量抽样点集。
- `stage263-decimate-polydata-lite`：加入教学版 decimate，按比例移除部分三角形。
- `stage264-smooth-polydata-lite`：加入简单 Laplacian smoothing，解释点邻接和迭代更新。
- `stage265-transform-filter`：加入 transform filter，把矩阵变换应用到数据点坐标。
- `stage266-append-filter-complete`：强化 append filter，处理属性数组合并和缺失数组策略。
- `stage267-glyph-source-lite`：加入 glyph source，生成 arrow、cube、sphere 等简单符号几何。
- `stage268-glyph-mapper-lite`：加入 glyph mapper，把点数据位置实例化为多个 glyph。
- `stage269-tube-filter-lite`：加入 tube filter，用 polyline 生成简化圆管。
- `stage270-contour-filter-improved`：改进 contour filter，支持多等值线和 cell data 边界说明。
- `stage271-marching-squares`：加入二维 marching squares，从 image slice 生成等值线。
- `stage272-image-threshold`：加入 image threshold，输出二值或截断后的 image data。
- `stage273-image-reslice-lite`：加入教学版 image reslice，解释采样平面和插值边界。
- `stage274-image-gradient`：加入 image gradient，计算二维或三维近似梯度。
- `stage275-probe-filter-lite`：加入 probe filter，用点位置从 image/grid 中采样标量。
- `stage276-clip-with-scalar`：加入按标量裁剪 polydata 的简化 filter。
- `stage277-extract-edges`：加入 extract edges，从 polygon/triangle cell 中提取边线。
- `stage278-feature-edges-lite`：加入 feature edges，按法线夹角提取特征边。
- `stage279-filter-benchmark-case`：建立 filter 性能和执行次数基准案例。
- `stage280-visualization-algorithms-overview`：总结 source、filter、mapper 在可视化算法链中的角色。

完成后，MiniVTK 会从“渲染教学框架”变成一个真正包含数据流、算法和渲染的小型 VTK 学习环境。

## Stage 281-300：教学工具、工程化和课程化收束

这一段把前 280 个 stage 整理成长期可学习、可展示、可回归测试的课程项目。

- `stage281-stage-dependency-graph`：生成 stage 依赖图，说明每个阶段从哪些概念演进而来。
- `stage282-stage-feature-index`：生成 stage 功能索引，按功能反查 stage。
- `stage283-class-responsibility-index`：生成类职责索引，说明每个 MiniVTK 类的教学职责。
- `stage284-vtk-class-mapping-table`：生成 MiniVTK 类到 VTK 5.10.1 类的映射表。
- `stage285-opengl-call-mapping-table`：生成 MiniVTK 封装对象到 OpenGL 调用的映射表。
- `stage286-pipeline-request-timeline-viewer`：显示一次 pipeline update 的 request 时间线。
- `stage287-render-pass-timeline-viewer`：显示一帧 render pass 的执行时间线。
- `stage288-object-lifetime-timeline-viewer`：显示对象创建、引用计数变化和销毁时间线。
- `stage289-memory-leak-teaching-case`：构造并定位一个引用计数泄漏教学案例。
- `stage290-pipeline-invalidation-teaching-case`：构造并定位一个 pipeline cache 失效教学案例。
- `stage291-render-state-bug-teaching-case`：构造并定位一个 OpenGL state 未恢复导致的渲染错误。
- `stage292-picking-bug-teaching-case`：构造并定位一个坐标转换或拾取射线错误。
- `stage293-shader-bug-teaching-case`：构造并定位一个 shader uniform / attribute 绑定错误。
- `stage294-regression-image-gallery`：生成回归图像结果索引，方便人工查看渲染差异。
- `stage295-all-stage-build-dashboard`：汇总所有 stage 的构建状态。
- `stage296-all-stage-test-dashboard`：汇总所有 stage 的测试状态。
- `stage297-all-stage-ppt-index`：生成所有 stage 中文 PPT 的索引页。
- `stage298-minivtk-reading-guide-book`：生成 MiniVTK 阅读指南，给出不同学习目标的阅读路线。
- `stage299-minivtk-architecture-final-review`：最终架构复盘，按对象、数据、pipeline、rendering、interaction 五层总结。
- `stage300-from-minivtk-to-vtk510`：最终阶段：从 MiniVTK 反读 VTK 5.10.1 的完整路径。

完成后，MiniVTK 不只是源码集合，而是一套可以持续教学、演示、测试和反向阅读 VTK 的课程化工程。

## 到 Stage 300 的能力边界

到 `stage300`，MiniVTK 应达到：

```text
能运行基础 3D 窗口和常见交互
能解释 VTK 对 OpenGL 状态、资源、shader、framebuffer、pass 的封装
能表达 PolyData、ImageData、StructuredGrid、UnstructuredGrid 的教学版结构
能运行一批简化可视化 filter
能解释 demand-driven pipeline 的 request、information、mtime 和 cache
能输出对象生命周期、pipeline、render pass、GPU 资源和源码映射调试信息
能从 MiniVTK 类反向定位 VTK 5.10.1 的源码阅读入口
```

仍然明确不做：

```text
完整 VTK ABI/API 兼容
完整跨平台窗口系统
完整文件格式生态
完整医学影像和科学计算算法
完整 OpenGL 新特性覆盖
完整模块系统和 wrapping 系统
```

## 阅读收益

如果目标是学习 VTK 对 OpenGL 的封装，重点阅读：

```text
stage21-30
stage101-120
stage221-240
stage217-219
```

如果目标是学习 VTK pipeline，重点阅读：

```text
stage81-89
stage141-160
stage286
stage290
```

如果目标是学习 VTK 数据模型和算法，重点阅读：

```text
stage71-80
stage121-140
stage241-280
```

如果目标是反向阅读真实 VTK 5.10.1 源码，重点阅读：

```text
stage195-200
stage201-220
stage284
stage298-300
```

## 结论

`stage01-100` 是第一卷：建立一个能运行、能渲染、能走基础 pipeline 的教学骨架。

`stage101-200` 是第二卷：把这个骨架变成 VTK 核心源码阅读的缩小模型。

`stage201-300` 应该是第三卷：把 MiniVTK 变成一套更完整的源码阅读课程、调试实验台和 OpenGL 封装研究模型。

如果继续推进 `stage301-400`，第四卷应从继续扩展概念转向源码 case study、可观测性系统、算法实验链、交互式场景编辑和 all-stage 课程化工具。详细规划见 [`400-stage-roadmap.md`](400-stage-roadmap.md)。

它的最终价值不是 stage 数量，而是让学习者能从一个足够小的实现出发，逐步理解真实 VTK 5.10.1 为什么会发展成现在的源码结构。
