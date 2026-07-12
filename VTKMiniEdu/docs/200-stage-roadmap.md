# MiniVTK 200 阶段学习路线

## 定位

`stage01-100` 已经形成一个教学版 VTK 骨架：原生 OpenGL 窗口、Renderer/Actor/Mapper、基础数据模型、基础 pipeline、对象系统、事件机制、reader、scene 和调试工具。

如果继续推进到 `stage200`，目标不应该是复刻完整 VTK，而是进入第二卷：

```text
从“能看懂基础 3D 显示链路”
推进到“能借 MiniVTK 反向阅读 VTK 5.10.1 核心源码”
```

`stage101-200` 的核心任务是深化五条主线：

```text
OpenGL 渲染后端
数据集体系
Pipeline / Executive
交互、拾取和 Widget
应用调试与源码阅读工具
```

## 设计原则

继续保持 `VTKMiniEdu` 的原始约束：

```text
源码少 > 功能完整
每个 stage 只新增一个主要概念
每个 stage 独立目录，不共享源码
文档统一使用中文
类名、函数名和文件名尽量接近 VTK
内部实现允许为了教学目的大幅简化
优先解释 VTK 为什么这样封装，而不是追求完整功能
```

`stage101-200` 仍然不追求：

```text
完整 VTK 模块系统
完整跨平台窗口系统
完整文件格式支持
完整 OpenGL 后端
完整数值算法库
```

它追求的是一个源码量可控的研究模型。

## 总体分段

```text
stage101-120  OpenGL 渲染深化
stage121-140  数据集体系深化
stage141-160  Pipeline / Executive 深化
stage161-180  交互、拾取和 Widget 深化
stage181-200  应用框架、调试工具和源码阅读闭环
```

推荐实施优先级：

```text
第一优先级：stage101-120  OpenGL 深化
第二优先级：stage141-160  Pipeline 深化
第三优先级：stage121-140  数据集深化
第四优先级：stage161-180  交互 Widget
第五优先级：stage181-200  阅读工具和总结
```

原因是本项目的核心目标是学习 VTK 对 OpenGL 的封装方法，所以第二卷应先强化渲染后端。

## Stage 101-120：OpenGL 渲染深化

这一段聚焦 VTK 如何把 OpenGL 对象、状态、shader、framebuffer 和 render pass 包装成可管理的后端。

- `stage101-texture-object`：加入 `vtkTextureObject`，封装 2D texture 的创建、绑定、上传和释放。
- `stage102-texture-mapping`：让 `vtkPolyData` 支持纹理坐标，并让 mapper 把纹理采样接入 shader。
- `stage103-shader-replacement-lite`：加入轻量 shader replacement 机制，模拟 VTK 在默认 shader 中插入用户代码片段。
- `stage104-uniform-manager`：加入 `vtkUniformManager`，集中管理 matrix、color、light、texture 等 uniform 设置。
- `stage105-opengl-error-check`：加入 OpenGL error 检查和错误日志，帮助定位后端状态错误。
- `stage106-framebuffer-object`：加入 `vtkOpenGLFramebufferObject`，封装 FBO 创建、绑定、附件和释放。
- `stage107-offscreen-render`：让 render window 支持离屏渲染一帧，不依赖窗口前台显示。
- `stage108-render-to-image`：把 framebuffer 颜色缓冲读回 CPU，形成最小图像结果。
- `stage109-depth-texture`：加入深度纹理附件，让渲染结果可以保留深度信息。
- `stage110-selection-pass`：加入颜色编码 selection pass，用不同颜色 id 表达不同 Actor。
- `stage111-hardware-selector-lite`：加入轻量 `vtkHardwareSelector`，封装选择 pass、颜色解码和选择结果。
- `stage112-translucent-pass`：把半透明对象渲染拆到独立 pass，区分 opaque 和 translucent。
- `stage113-alpha-blend-state`：在 `vtkOpenGLState` 中加入 blend 状态缓存，管理 alpha blending。
- `stage114-depth-peeling-lite`：加入教学版 depth peeling 流程，解释透明排序为什么需要多 pass。
- `stage115-render-pass-categories`：把 pass 分成 opaque、translucent、overlay 等类别。
- `stage116-shader-cache`：加入 shader program 缓存，避免重复编译同一组 shader。
- `stage117-gpu-resource-lifecycle`：整理 VAO、VBO、texture、shader、FBO 的生命周期和释放路径。
- `stage118-mapper-resource-release`：让 mapper 在输入数据变化或窗口释放时主动释放 GPU 资源。
- `stage119-opengl-backend-summary`：加入总结类和文档，梳理 OpenGL 后端对象之间的关系。
- `stage120-opengl-debug-viewer`：加入渲染资源调试输出，显示当前 frame 使用的 shader、buffer、texture 和 pass。

完成后，MiniVTK 的 OpenGL 层会更接近 VTK `Rendering/OpenGL` 的缩小模型。

## Stage 121-140：数据集体系深化

这一段把 `vtkPolyData` 扩展为更完整的 VTK 数据集视角。

- `stage121-image-data`：加入 `vtkImageData`，表达规则体素数据。
- `stage122-image-geometry`：为 ImageData 加入 dimensions、spacing、origin 和 bounds。
- `stage123-image-slice-mapper`：加入轻量 image slice mapper，显示二维切片。
- `stage124-image-color-mapping`：让 ImageData 支持灰度和 lookup table 映射。
- `stage125-structured-grid`：加入 `vtkStructuredGrid`，表达结构化点集。
- `stage126-structured-grid-cell-query`：支持结构网格 cell 查询和点 id 到 cell 的映射。
- `stage127-rectilinear-grid`：加入 `vtkRectilinearGrid`，表达非均匀坐标轴网格。
- `stage128-unstructured-grid`：加入 `vtkUnstructuredGrid` 骨架，保存点和任意 cell。
- `stage129-tetra-cell`：加入四面体 cell 类型和基础几何访问。
- `stage130-hexahedron-cell`：加入六面体 cell 类型和基础几何访问。
- `stage131-generic-cell`：加入 `vtkGenericCell`，用统一接口访问不同 cell 类型。
- `stage132-cell-locator-lite`：加入简单 cell locator，用 bounds 加速 cell 查找。
- `stage133-point-locator-lite`：加入简单 point locator，支持最近点查找。
- `stage134-dataset-attributes`：强化 `vtkDataSetAttributes`，统一 point data 和 cell data 的数组访问、名字查询、删除数组和 active attribute 角色复制。
- `stage135-field-data`：加入轻量 `vtkFieldData`，让 `vtkDataObject` 保存不绑定具体 point/cell 的非几何属性数组。
- `stage136-data-array-types`：扩展 `vtkDataArray` 具体类型，加入 int、double、unsigned char 三种数组并保留统一组件访问接口。
- `stage137-typed-array-dispatch`：加入教学版 `vtkTypedArrayDispatcher`，把 `vtkDataArray*` 分派到 float、double、int、unsigned char 类型化 worker。
- `stage138-dataset-bounds-cache`：为 `vtkPolyData` 和 `vtkUnstructuredGrid` 加入 bounds 缓存、构建时间和 `Modified()` 失效策略。
- `stage139-dataset-copy-summary`：加入 `vtkDataSetCopySummary`，总结 `CopyStructure`、`ShallowCopy`、`DeepCopy` 的结构、属性和所有权语义。
- `stage140-dataset-overview`：加入 `vtkDataSetOverview`，总览 `DataObject`、`DataSet`、多种数据集、属性数组、locator、bounds cache 和复制语义。

完成后，MiniVTK 可以解释 VTK 为什么把数据对象分成 DataObject、DataSet、PolyData、ImageData 和 UnstructuredGrid。

## Stage 141-160：Pipeline / Executive 深化

这一段把 `Update()` 链式执行推进到更接近 VTK demand-driven pipeline 的模型。

- `stage141-information-key`：加入 `vtkInformationKey`，让 `vtkInformation` 支持以 `location::name` key 对象读写 integer、string 和 extent。
- `stage142-information-key-types`：加入 integer、string、double-vector 三种 typed information key，并让 key 自己封装 `Set/Get`。
- `stage143-executive-request-pipeline`：让 `vtkExecutive` 一次 update 记录 `REQUEST_INFORMATION`、`REQUEST_UPDATE_EXTENT`、`REQUEST_DATA` 三段 request。
- `stage144-pipeline-timestamps`：区分算法 MTime、输出数据 MTime 和执行时间，并说明跨对象时间戳必须来自统一时间源。
- `stage145-demand-driven-pipeline`：让 `vtkExecutive` 在 `REQUEST_DATA` 阶段根据时间戳决定执行或跳过 `RequestData()`。
- `stage146-source-filter-sink`：按输入连接和输出端口数量识别 source、filter、sink 三类 pipeline 节点角色。
- `stage147-multi-input-filter`：加入 `vtkTwoInputPolyDataFilter`，展示一个 filter 如何读取两个 input port 的上游输出。
- `stage148-append-polydata`：加入 `vtkAppendPolyData`，合并两个输入的点和三角形，并处理第二个输入的 point id 偏移。
- `stage149-pass-through-filter`：加入 `vtkPassThroughFilter`，用不改变几何的 filter 观察 pipeline 执行和 cache hit。
- `stage150-streaming-extent`：加入 `vtkStreamingExtentSource`，用 whole extent 和 update extent 展示局部数据请求。
- `stage151-image-streaming`：加入 `vtkStreamingImageSource`，把 requested extent 映射为局部 `vtkImageData` dimensions 和 scalar buffer。
- `stage152-abort-execute`：给 `vtkPolyDataAlgorithm` 加入协作式 abort flag，并让 executive 记录最近一次数据请求是否中断。
- `stage153-progress-observer-chain`：加入 `vtkProgressForwarder`，把子算法 `ProgressEvent` 映射并转发为父算法进度。
- `stage154-error-propagation`：加入 `vtkErrorForwarder`，把子算法 `ErrorEvent` 转发为父算法错误状态和 ErrorEvent。
- `stage155-pipeline-cache-invalidation`：加入 `vtkPipelineCacheInspector`，集中解释 build time、algorithm mtime 和 cache invalidation 规则。
- `stage156-executive-debug-graph`：加入 `vtkExecutiveDebugGraph`，把 executive request 历史输出为节点和相邻调度边。
- `stage157-pipeline-profiler`：加入 `vtkPipelineProfiler`，包装算法 `Update()` 并记录执行次数、最近耗时和累计耗时。
- `stage158-information-debug-dump`：加入 `vtkInformationDebugDump`，把 request 中的 `request-name` 和 `update-extent` 输出为可读文本。
- `stage159-pipeline-case-study`：加入 `vtkPipelineCaseStudy`，串起 `vtkSphereSource -> vtkPolyDataNormals -> vtkPolyDataMapper` 的完整阅读样例。
- `stage160-pipeline-overview`：加入 `vtkPipelineOverview`，总结 Algorithm、Executive、Request、Information 和 Mapper 的职责关系。

完成后，MiniVTK 会更适合对照阅读 VTK 的 `vtkExecutive`、`vtkDemandDrivenPipeline` 和 `vtkInformation`。

## Stage 161-180：交互、拾取和 Widget 深化

这一段让原生 3D 窗口更接近真实 VTK viewer 的交互结构。

- `stage161-area-picker`：加入 `vtkAreaPicker`，保存屏幕矩形区域并记录落入区域的 actor 选择结果。
- `stage162-frustum-selection`：加入 `vtkSelectionFrustum`，把标准化屏幕矩形和 near/far 深度转换为 8 个选择视锥角点。
- `stage163-hardware-pick-result`：加入 `vtkHardwarePickResult`，把 `vtkHardwareSelector` 的 selected id 和屏幕坐标封装成独立结果对象。
- `stage164-selection-node`：加入 `vtkSelectionNode`，用 field type、content type 和 id 列表表达 actor、cell 或 point 选择。
- `stage165-selection-object`：加入 `vtkSelection`，用节点集合保存一次选择操作中的多个 `vtkSelectionNode`。
- `stage166-highlight-mapper`：让 `vtkPolyDataMapper` 接收 `vtkSelection`，保存 cell/point 级高亮 id 列表并支持查询。
- `stage167-rubber-band-interactor-style`：加入 `vtkInteractorStyleRubberBandPick`，把鼠标拖拽转换为 `vtkAreaPicker` 框选区域。
- `stage168-trackball-actor-style`：加入 `vtkInteractorStyleTrackballActor`，把鼠标拖拽转换为目标 Actor 的 XY 平移。
- `stage169-interactor-style-switch`：加入 `vtkInteractorStyleSwitch`，按当前 active style 在相机、框选和 Actor 拖动模式之间转发事件。
- `stage170-widget-representation`：加入 `vtkWidgetRepresentation`，把 widget 的交互逻辑和显示状态分离。
- `stage171-handle-widget`：加入 `vtkHandleWidget`，表达一个可拖拽控制点及其 representation 同步移动。
- `stage172-plane-widget`：加入 `vtkPlaneWidget`，保存 origin/normal 并用鼠标拖动平移交互平面。
- `stage173-clip-plane-widget-demo`：加入 `vtkClipPlaneWidgetConnector`，把 plane widget 的参数同步到 `vtkClipPolyData`。
- `stage174-scalar-bar-actor`：加入 `vtkScalarBarActor`，绑定 lookup table 并生成颜色条采样色段。
- `stage175-text-actor-lite`：加入 `vtkTextActor`，保存屏幕文字内容、位置、颜色和字号。
- `stage176-corner-annotation`：加入 `vtkCornerAnnotation`，用四个 `vtkTextActor` 管理窗口四角注释文字。
- `stage177-camera-orientation-widget`：加入 `vtkCameraOrientationWidget`，从相机提取 forward、up、right 方向供方向标记使用。
- `stage178-measurement-widget`：加入 `vtkMeasurementWidget`，用两个端点计算距离并同步文字标签。
- `stage179-interaction-debug-trace`：加入 `vtkInteractionDebugTrace`，记录鼠标、键盘事件及其处理目标。
- `stage180-interaction-overview`：加入 `vtkInteractionOverview`，总结 interactor、style、widget、representation、selection 的分层关系。

完成后，MiniVTK 可以帮助理解 VTK 交互系统为什么要拆成 interactor、style、widget 和 representation。

## Stage 181-200：应用框架、调试工具和源码阅读闭环

最后一段把 MiniVTK 从教学 demo 收束成 VTK 源码阅读辅助系统。

- `stage181-module-layout-notes`：加入 `vtkModuleLayoutNotes`，整理 MiniVTK 模块边界和对应 VTK 源码目录。
- `stage182-class-hierarchy-dumper`：加入 `vtkClassHierarchyDumper`，手工登记并输出 MiniVTK 类继承关系。
- `stage183-object-registry`：加入 `vtkObjectRegistry`，运行时登记对象指针并按类统计。
- `stage184-live-object-report`：加入 `vtkLiveObjectReport`，根据对象注册表输出存活对象数量、分类统计和残留警告。
- `stage185-render-resource-report`：加入 `vtkRenderResourceReport`，统计并输出 OpenGL buffer、VAO、texture、shader 和 framebuffer 数量。
- `stage186-pipeline-inspector`：加入 `vtkPipelineInspector`，记录并输出算法节点、端口数量和连接关系。
- `stage187-scene-inspector`：加入 `vtkSceneInspector`，记录并输出 renderer、actor、mapper、data 的场景结构。
- `stage188-property-editor-lite`：加入 `vtkPropertyEditorLite`，运行时修改颜色、线宽、点大小和显示模式。
- `stage189-camera-control-panel-lite`：加入 `vtkCameraControlPanelLite`，运行时修改相机位置、焦点、投影和裁剪范围。
- `stage190-mini-console-commands`：加入 `vtkMiniConsoleCommands`，用文本命令修改 viewer 的 actor 属性和 active camera。
- `stage191-scripted-scene-file`：加入 `vtkScriptedSceneFile`，从文本脚本逐行执行 viewer 命令。
- `stage192-regression-image-test-lite`：加入 `vtkRegressionImageTestLite`，比较两张 `vtkImageBuffer` 的像素差异。
- `stage193-golden-data-test`：加入 `vtkGoldenDataTest`，比较 `vtkPolyData` 的点数、cell 数和 bounds 摘要。
- `stage194-performance-counter`：加入 `vtkPerformanceCounter`，统计帧数、draw call、buffer upload 和 pipeline update。
- `stage195-vtk-source-map`：加入 `vtkSourceMap`，建立 MiniVTK 关键类到 VTK 5.10.1 源码文件的映射。
- `stage196-opengl-source-reading-guide`：加入 `vtkOpenGLSourceReadingGuide`，给出 VTK 5.10.1 OpenGL 封装源码阅读顺序。
- `stage197-pipeline-source-reading-guide`：加入 `vtkPipelineSourceReadingGuide`，给出 VTK 5.10.1 pipeline 源码阅读顺序。
- `stage198-object-model-reading-guide`：加入 `vtkObjectModelReadingGuide`，给出 VTK 5.10.1 对象模型源码阅读顺序。
- `stage199-minivtk-architecture-book`：加入 `vtkMiniVTKArchitectureBook`，按架构主题汇总 MiniVTK 学习路径。
- `stage200-minivtk-final-overview`：加入 `vtkMiniVTKFinalOverview`，总结 1-200 阶段并给出后续专题方向。

完成后，MiniVTK 不只是一个缩小版渲染框架，而是一个可以反向辅助阅读 VTK 5.10.1 的教学模型。

## 到 Stage 200 的能力边界

到 `stage200`，MiniVTK 应达到：

```text
能显示 PolyData / ImageData / 部分 Grid 数据
能解释 Renderer / Actor / Mapper / OpenGL backend 的关系
能展示 texture、FBO、selection pass、shader cache 等 OpenGL 封装
能解释 VTK pipeline 的 request、information、executive 和 update extent
能表达 picker、selection、interactor style、widget representation 的交互分层
能输出对象、pipeline、scene、GPU 资源和源码映射调试信息
```

仍然明确不做：

```text
完整 VTK 兼容
完整医学影像算法
完整 CAD/CAE 数据结构
完整多平台窗口抽象
完整 OpenGL 新特性覆盖
```

## 阅读收益

如果目标是学习 VTK 对 OpenGL 的封装，应重点阅读：

```text
stage101-120
stage21-30
stage41-51
stage58-60
```

如果目标是学习 VTK pipeline，应重点阅读：

```text
stage141-160
stage81-89
stage09-10
```

如果目标是学习 VTK 数据模型，应重点阅读：

```text
stage121-140
stage71-80
stage31-40
```

如果目标是对照真实 VTK 5.10.1 源码，应重点阅读：

```text
stage181-200
stage195-198
```

## 结论

`stage01-100` 是 MiniVTK 的第一卷：建立一个能运行、能渲染、能走基础 pipeline 的教学骨架。

`stage101-200` 应该是第二卷：把这个骨架变成 VTK 核心源码阅读的缩小模型。

如果继续推进 `stage201-300`，第三卷应从功能扩展转向源码对照阅读、OpenGL 后端成熟化、可视化算法小闭环和课程化工具。详细规划见 [`300-stage-roadmap.md`](300-stage-roadmap.md)。

它的最终价值不是功能数量，而是让每一个 VTK 关键概念都有一个更小、更直接、更容易调试的版本可以对照阅读。
