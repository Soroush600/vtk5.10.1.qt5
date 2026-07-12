# VTKMiniEdu

这是一个教学用 MiniVTK 源码目录，用来学习 VTK 5 风格的原生 OpenGL 渲染封装思路。

本目录不修改、不依赖现有 `VTK5.10.1` 源码树。每个 stage 都是独立代码目录，故意不共享源码，方便逐阶段对比学习。

代码保留 VTK 风格类名，但不兼容真实 VTK 的 ABI/API。

## 文档约定

`VTKMiniEdu` 相关设计文档、说明文档统一使用中文。

代码里的类名、函数名和文件名保持 VTK/C++ 风格；如果需要写代码注释，也优先使用中文说明设计意图。

## 阶段目录

- `stage01-static-opengl`：原生 Win32 OpenGL 独立窗口，显示一个程序生成的球体。
- `stage02-interactor`：加入 Win32 鼠标交互和 Trackball 风格相机控制。
- `stage03-camera-model`：提炼 `vtkCamera`，保存 position、focal point、view up。
- `stage04-actor-property`：加入 `vtkProperty`，控制颜色、点线面显示方式和线宽点大小。
- `stage05-transform`：加入 `vtkMatrix4x4`、`vtkTransform` 和 Actor 模型变换。
- `stage06-multiple-actors`：Renderer 支持多个 Actor，展示场景列表管理。
- `stage07-lighting`：加入 `vtkLight`，把灯光状态翻译到 OpenGL 固定管线。
- `stage08-polydata-normals`：加入 `vtkPolyDataNormals`，为光照准备点法线。
- `stage09-basic-pipeline`：加入最小数据管线，支持 `GetOutputPort()` 和 `SetInputConnection()`。
- `stage10-modified-time`：加入 ModifiedTime 和算法缓存，展示管线按需更新。
- `stage11-object-base`：加入 `vtkObjectBase`、`vtkObject` 和引用计数基础。
- `stage12-smart-pointer`：加入 `vtkSmartPointer` 和 `vtkNew`，简化对象生命周期管理。
- `stage13-object-factory-lite`：加入极简对象工厂，`vtkRenderWindow::New()` 返回 Win32 OpenGL 实现。
- `stage14-command-observer`：加入 `vtkCommand`、`vtkCallbackCommand` 和事件观察者机制。
- `stage15-picker`：加入 `vtkPicker`，支持世界空间射线拾取 Actor。
- `stage16-bounding-box`：加入 `vtkBoundingBox`，支持 PolyData、Actor、Renderer 的 bounds。
- `stage17-reset-camera`：加入 `vtkRenderer::ResetCamera()`，根据场景 bounds 自动摆放相机。
- `stage18-clipping-range`：加入相机裁剪范围，并传递给 `gluPerspective`。
- `stage19-view-angle`：加入相机 ViewAngle，并让 `ResetCamera()` 和投影矩阵使用它。
- `stage20-parallel-projection`：加入平行投影模式，并在 `glOrtho` 和 `gluPerspective` 间切换。
- `stage21-render-backend-abstraction`：拆出 `vtkMapper` 和 `vtkOpenGLPolyDataMapper`，开始区分公共 Mapper API 与 OpenGL 后端实现。
- `stage22-opengl-state-cache`：加入 `vtkOpenGLState`，集中缓存和应用 Property 对应的 OpenGL 状态。
- `stage23-opengl-buffer-object`：加入 `vtkOpenGLBufferObject`，让 OpenGL mapper 能把 PolyData 顶点展开为可缓存的 buffer 数据。
- `stage24-opengl-vertex-array-object`：加入 `vtkOpenGLVertexArrayObject`，记录 attribute 与 buffer 的绑定关系。
- `stage25-shader-program`：加入 `vtkShaderProgram`，保存 shader source、attribute location 和简单 uniform。
- `stage26-modern-polydata-mapper`：把 OpenGL state、buffer、VAO、shader 串成现代 PolyData mapper 的资源准备链路。
- `stage27-shader-lighting`：加入 normal buffer、`normalMC` attribute 和灯光 uniform，建立 shader 光照数据通路。
- `stage28-gpu-resource-mtime`：让 PolyData MTime 驱动 mapper 的 GPU 资源缓存重建判断。
- `stage29-camera-matrix`：让 `vtkCamera` 显式生成 view/projection/composite matrix，并传入 shader uniform。
- `stage30-render-pass-lite`：加入最小 `vtkRenderPass`，让 Renderer 的 Actor 渲染循环可以由 pass 接管。
- `stage31-data-array`：提炼 `vtkDataArray` / `vtkFloatArray`，表示带分量的数值数组。
- `stage32-point-data-cell-data`：让 `vtkPolyData` 拥有 `vtkPointData` 和 `vtkCellData`。
- `stage33-scalar-color-mapping`：让 mapper 根据标量数组生成顶点颜色。
- `stage34-lookup-table`：加入 `vtkLookupTable`，独立管理标量到颜色的映射规则。
- `stage35-polydata-reader`：读取一个极简教学版 PolyData 文本文件。
- `stage36-stl-reader`：读取 ASCII STL 三角面片模型。
- `stage37-obj-reader-lite`：读取 OBJ 中最基础的 `v` 和 `f` 面片。
- `stage38-polydata-writer`：把 `vtkPolyData` 写回极简教学文本格式。
- `stage39-selection-highlight`：把 picking 结果转成可见的 Actor 级高亮。
- `stage40-mini-viewer-framework`：把 reader、filter、mapper、actor、renderer、render window、interactor 串成一个最小模型查看器框架。
- `stage41-render-state`：加入 `vtkRenderState`，保存当前帧 renderer、camera、窗口尺寸、aspect ratio 和 frame id。
- `stage42-render-pass-chain`：加入 `vtkRenderPassChain`，让多个 render pass 可以按顺序组成一帧渲染流程。
- `stage43-depth-buffer-selection`：在 `vtkRenderState` 中加入 depth buffer、depth test 和 depth peeling 策略选择。
- `stage44-coordinate-system`：加入 `vtkCoordinate` 和坐标系统枚举，显式区分 world、display、normalized display 等空间。
- `stage45-world-display-conversion`：让 `vtkCoordinate` 使用 camera composite matrix 完成 world 到 display 的投影。
- `stage46-camera-pick-ray`：让 `vtkCamera` 根据 display 坐标生成世界空间拾取射线。
- `stage47-interactor-event-router`：加入 `vtkInteractorEventRouter`，把 Win32 鼠标消息路由到 interactor style。
- `stage48-widget-base`：加入 `vtkWidget` 基类，让 widget 可以优先处理并消费交互事件。
- `stage49-box-widget-lite`：加入轻量 `vtkBoxWidget`，保存 bounds 并响应左键拖拽位移。
- `stage50-axes-actor`：加入轻量 `vtkAxesActor`，表达 X/Y/Z 三条坐标轴的端点和标签。
- `stage51-orientation-marker`：加入 `vtkOrientationMarkerWidget`，管理 axes marker 和归一化 viewport。
- `stage52-polydata-clean`：加入 `vtkCleanPolyData`，合并重复点并重映射三角形索引。
- `stage53-triangle-filter`：加入 `vtkTriangleFilter`，并支持把 quad cell 拆成两个 triangle。
- `stage54-elevation-filter`：加入 `vtkElevationFilter`，根据点在方向线上的投影生成点标量。
- `stage55-contour-filter-lite`：加入轻量 `vtkContourFilter`，从三角形点标量中插值生成等值线段。
- `stage56-clip-polydata-lite`：加入轻量 `vtkClipPolyData`，按平面正侧保留或丢弃三角形。
- `stage57-plane-implicit-function`：加入 `vtkImplicitFunction` 和 `vtkPlane`，让 clip filter 使用隐函数分类点。
- `stage58-gpu-resource-manager`：加入 `vtkGPUResourceManager`，集中管理 buffer 上传时间戳和统一释放。
- `stage59-debug-logger`：加入 `vtkDebugLogger`，按分类记录教学版渲染、资源和管线事件。
- `stage60-mini-application-shell`：加入 `vtkMiniApplication`，把 viewer、窗口配置、输入文件和 logger 收束成应用入口。
- `stage61-polydata-lines-rendering`：让 `vtkOpenGLPolyDataMapper` 把 `vtkPolyData` 的线段 cell 展开为独立线段顶点缓冲，并在原生 OpenGL 窗口中绘制。
- `stage62-polydata-points-rendering`：加入 vertex cell，让 `vtkPolyData` 中的独立点可以通过点顶点缓冲和 `GL_POINTS` 绘制。
- `stage63-prop-base`：提炼 `vtkProp`，让 `vtkActor` 拥有统一的可渲染对象基类和公共 Render 入口。
- `stage64-prop3d-base`：提炼 `vtkProp3D`，把 3D 对象共有的 transform 从 Actor 上移到三维 prop 基类。
- `stage65-actor-visibility-pickable`：为 `vtkActor` 加入 visibility、pickable、dragable 开关，并让渲染、bounds 和拾取路径使用这些状态。
- `stage66-prop-collection`：加入 `vtkPropCollection`，让 renderer 通过 view props 保存可渲染对象集合，同时保留 Actor 兼容接口。
- `stage67-assembly-transform`：加入轻量 `vtkAssembly`，管理多个 `vtkProp3D` 子节点，并在 bounds 计算中体现父子 transform 累计。
- `stage68-renderer-layering`：让 `vtkRenderer` 保存 layer，并让 render window 按 layer 顺序渲染多个 renderer。
- `stage69-renderer-viewport`：为 `vtkRenderer` 加入归一化 viewport，并让 render window 把它换算成像素级 OpenGL viewport。
- `stage70-multiple-renderers`：让 `vtkMiniViewer` 同时配置主 renderer 和 overlay renderer，形成多 renderer 的最小应用闭环。
- `stage71-cell-array`：加入 `vtkCellArray`，用通用可变长度 point id 列表表达 cell，并让 `vtkPolyData` 的 lines 暴露该结构。
- `stage72-polyline-cell`：加入 polyline cell，用 `vtkCellArray` 保存多个 point id，并在 mapper 中展开为连续线段绘制。
- `stage73-polygon-cell`：加入 polygon cell，用 `vtkCellArray` 保存多边形 point id，并在 mapper 中扇形三角化为三角形顶点。
- `stage74-cell-types`：加入 VTK 风格 cell type 常量，并让 `vtkPolyData` 按全局 cell 插入顺序记录和查询 cell 类型。
- `stage75-cell-data-scalar-mapping`：让 mapper 在没有点标量时使用 cell scalars，并把一个 triangle cell 的颜色复制到其生成的所有顶点。
- `stage76-point-cell-id-mapping`：让 mapper 记录渲染顶点到原始 point id 和 cell id 的映射，先覆盖 triangle 顶点展开路径。
- `stage77-polydata-copy-structure`：给 `vtkPolyData` 加入 `CopyStructure()`，只复制 points 和 cell 拓扑，不复制 point data / cell data。
- `stage78-polydata-shallow-deep-copy`：给 `vtkPolyData` 加入 `ShallowCopy()` 和 `DeepCopy()`，区分属性数组共享和克隆。
- `stage79-data-object-base`：提炼 `vtkDataObject`，让 `vtkPolyData` 拥有统一的数据对象基类和类型标识。
- `stage80-dataset-base`：提炼 `vtkDataSet`，把点数、cell 数和 bounds 这些几何数据集公共接口放到 `vtkPolyData` 之上。
- `stage81-executive-lite`：加入极简 `vtkExecutive`，让算法 `Update()` 先进入 executive，再由它调度内部执行。
- `stage82-pipeline-request-object`：加入极简 `vtkPipelineRequest`，让 executive 用 `REQUEST_DATA` 表达一次数据生成请求。
- `stage83-information-object`：加入极简 `vtkInformation`，让 request 可以携带字符串和整数形式的管线元信息。
- `stage84-algorithm-input-vector`：让 `vtkPolyDataAlgorithm` 用输入端口向量保存多个 `vtkAlgorithmOutput` 连接，并保留旧的单输入接口。
- `stage85-multiple-output-ports`：让 `vtkPolyDataAlgorithm` 用输出端口向量管理多个 `vtkAlgorithmOutput`，端口对象记录 producer 和 index。
- `stage86-update-extent-lite`：加入轻量 update extent，让算法把 6 元整数范围写入 `REQUEST_DATA` 的 `vtkInformation`。
- `stage87-progress-event`：加入 `ProgressEvent`，让算法真正执行 `RequestData()` 时通过 observer 报告 0.0 到 1.0 的进度。
- `stage88-error-event`：加入 `ErrorEvent` / `WarningEvent` 和算法错误状态，让 reader 文件错误通过 observer 传播。
- `stage89-pipeline-debug-trace`：让 `vtkExecutive` 可挂接 `vtkDebugLogger`，记录 request update、RequestData 执行和 cache hit。
- `stage90-reader-factory`：加入 `vtkReaderFactory`，根据文件扩展名创建教学版 PolyData、STL 或 OBJ reader。
- `stage91-scene-loader-lite`：加入轻量 `vtkSceneLoader`，把 reader factory、reader、mapper 和 renderer reset 串成最小场景加载流程。
- `stage92-camera-bookmark`：加入 `vtkCameraBookmark`，保存和恢复相机位置、焦点、view up、投影参数和裁剪范围。
- `stage93-render-window-size-dpi`：让 render window 显式区分逻辑窗口尺寸、framebuffer 像素尺寸和像素比例，并用 framebuffer 像素计算 renderer viewport。
- `stage94-render-timer`：加入轻量 `vtkRenderTimer`，记录整帧 render、pipeline update 和 mapper buffer upload 的最近耗时与计数。
- `stage95-pipeline-graph-dump`：加入 `vtkPipelineGraphDumper`，从指定算法向上游遍历 input connection，并导出节点、端口和边的文本图。
- `stage96-object-debug-name`：给 `vtkObject` 加入 debug name，并让 pipeline graph dump 输出可读对象名。
- `stage97-reference-count-trace`：让 `vtkObjectBase` 可挂接 `vtkDebugLogger`，记录 `Register` / `UnRegister` 后的引用计数变化。
- `stage98-scene-serialization-lite`：加入 `vtkSceneDescription`，用极简文本保存数据文件名、actor 颜色/平移和相机状态。
- `stage99-mini-viewer-command-line`：增强 `vtkMiniApplication`，解析 `--input`、`--scene`、`--size`、`--title` 和 `--debug`，把数据加载、场景恢复和窗口配置串起来。
- `stage100-mini-vtk-overview`：加入 `vtkMiniVTKOverview` 和总结文档，收束 1-100 的渲染、数据模型、管线和调试/应用四条主线。
- `stage101-texture-object`：加入 `vtkTextureObject`，封装教学版 2D texture 句柄、尺寸、上传时间和资源释放入口。
- `stage102-texture-mapping`：加入 point texture coordinates，让 OpenGL mapper 展开 `tcoordMC` 并关联 `vtkTextureObject`。
- `stage103-shader-replacement-lite`：加入轻量 shader replacement，让默认 shader 模板可以通过 `//VTK::...::Impl` 标记插入或替换代码。
- `stage104-uniform-manager`：加入 `vtkUniformManager`，集中保存并应用颜色、灯光、纹理开关和相机矩阵等 shader uniform。
- `stage105-opengl-error-check`：加入 `vtkOpenGLErrorChecker`，统一记录 OpenGL 后端错误码、操作名和调试日志。
- `stage106-framebuffer-object`：加入 `vtkOpenGLFramebufferObject`，封装教学版 FBO 句柄、color texture、depth attachment、绑定和释放状态。
- `stage107-offscreen-render`：加入 `vtkOffscreenRenderTarget`，组合 color texture 和 FBO，表达离屏渲染一帧的 begin/end 生命周期。
- `stage108-render-to-image`：加入 `vtkImageBuffer`，让离屏目标可以把 color texture 的 RGBA 像素读回为内存图像。
- `stage109-depth-texture`：加入 depth texture 附件，让离屏目标可以保存并读回单分量深度图像。
- `stage110-selection-pass`：加入 `vtkSelectionPass`，用 RGB 颜色编码对象 id，并从离屏图像像素解码选择 id。
- `stage111-hardware-selector-lite`：加入轻量 `vtkHardwareSelector`，封装选择区域、离屏选择缓冲、selection pass 和像素 id 解码。
- `stage112-translucent-pass`：加入 `vtkTranslucentPass` 和 property opacity，把 actor 分为 opaque 与 translucent 两组并先画不透明对象。
- `stage113-alpha-blend-state`：在 `vtkOpenGLState` 中加入 blend 状态缓存，并让 translucent pass 在透明段打开 alpha blending。
- `stage114-depth-peeling-lite`：加入教学版 `vtkDepthPeelingPass`，用多层离屏目标和 depth image 表达透明对象多 pass 剥离流程。
- `stage115-render-pass-categories`：加入 `vtkRenderPassCollection`，按 opaque、translucent、overlay 三类组织和调度 render pass。
- `stage116-shader-cache`：加入 `vtkShaderCache`，按 shader 源码生成 key 复用已编译的 `vtkShaderProgram`。
- `stage117-gpu-resource-lifecycle`：扩展 `vtkGPUResourceManager`，统一追踪并释放 VBO、VAO、texture、shader cache 和 FBO。
- `stage118-mapper-resource-release`：让 `vtkOpenGLPolyDataMapper` 在输入变化或显式释放时清空 VBO、VAO、映射缓存和 build time。
- `stage119-opengl-backend-summary`：加入 `vtkOpenGLBackendSummary`，用中文对象/关系列表梳理 MiniVTK OpenGL 后端结构。
- `stage120-opengl-debug-viewer`：加入 `vtkOpenGLDebugViewer`，输出当前 frame 的 shader、buffer、texture、pass 和资源追踪状态。
- `stage121-image-data`：加入 `vtkImageData`，用 dimensions 和 i/j/k 标量访问表达规则体素数据。
- `stage122-image-geometry`：为 `vtkImageData` 加入 origin、spacing、按 i/j/k 计算点坐标和 bounds。
- `stage123-image-slice-mapper`：加入轻量 `vtkImageSliceMapper`，从 `vtkImageData` 提取 Z 向二维切片的角点、bounds 和标量范围。
- `stage124-image-color-mapping`：加入轻量 `vtkImageColorMapper`，把 image slice 标量映射为灰度 RGBA 像素并支持 window/level。
- `stage125-structured-grid`：加入轻量 `vtkStructuredGrid`，用规则 i/j/k 拓扑和显式点坐标表达结构化点集。
- `stage126-structured-grid-cell-query`：为 `vtkStructuredGrid` 加入 cell id、cell 角点 point id 和 point 到相邻 cell 的查询。
- `stage127-rectilinear-grid`：加入轻量 `vtkRectilinearGrid`，用规则 i/j/k 拓扑和 X/Y/Z 三个一维坐标数组表达非均匀坐标轴网格。
- `stage128-unstructured-grid`：加入轻量 `vtkUnstructuredGrid`，用显式点数组和显式 cell 类型/point id 列表表达非结构网格骨架。
- `stage129-tetra-cell`：加入轻量 `vtkTetra`，提供四面体点访问、bounds、中心点和体积计算。
- `stage130-hexahedron-cell`：加入轻量 `vtkHexahedron`，提供六面体 8 点访问、bounds、中心点和轴对齐体积计算。
- `stage131-generic-cell`：加入轻量 `vtkGenericCell`，用统一接口拷贝并访问 tetra/hexahedron 的 cell 类型、点、bounds 和中心点。
- `stage132-cell-locator-lite`：加入轻量 `vtkCellLocator`，为 `vtkUnstructuredGrid` 的 cell 缓存 bounds 并按点做候选 cell 查找。
- `stage133-point-locator-lite`：加入轻量 `vtkPointLocator`，缓存 `vtkUnstructuredGrid` 点坐标并用线性扫描支持最近点查找。
- `stage134-dataset-attributes`：强化 `vtkDataSetAttributes`，统一 point data 和 cell data 的数组访问、名字查询、删除数组和 active attribute 角色复制。
- `stage135-field-data`：加入轻量 `vtkFieldData`，让 `vtkDataObject` 保存不绑定具体 point/cell 的非几何属性数组。
- `stage136-data-array-types`：扩展 `vtkDataArray` 具体类型，加入 int、double、unsigned char 三种数组并保留统一组件访问接口。
- `stage137-typed-array-dispatch`：加入教学版 `vtkTypedArrayDispatcher`，把 `vtkDataArray*` 分派到 float、double、int、unsigned char 类型化 worker。
- `stage138-dataset-bounds-cache`：为 `vtkPolyData` 和 `vtkUnstructuredGrid` 加入 bounds 缓存、构建时间和 `Modified()` 失效策略。
- `stage139-dataset-copy-summary`：加入 `vtkDataSetCopySummary`，总结 `CopyStructure`、`ShallowCopy`、`DeepCopy` 的结构、属性和所有权语义。
- `stage140-dataset-overview`：加入 `vtkDataSetOverview`，总览 `DataObject`、`DataSet`、多种数据集、属性数组、locator、bounds cache 和复制语义。
- `stage141-information-key`：加入 `vtkInformationKey`，让 `vtkInformation` 支持以 `location::name` key 对象读写 integer、string 和 extent。
- `stage142-information-key-types`：加入 integer、string、double-vector 三种 typed information key，并让 key 自己封装 `Set/Get`。
- `stage143-executive-request-pipeline`：让 `vtkExecutive` 一次 update 记录 `REQUEST_INFORMATION`、`REQUEST_UPDATE_EXTENT`、`REQUEST_DATA` 三段 request。
- `stage144-pipeline-timestamps`：区分算法 MTime、输出数据 MTime 和执行时间，并让 `vtkPolyData` 接入统一时间源。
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
- `stage201-vtk-object-source-reading`：加入 `vtkObjectSourceReading`，对照阅读 `vtkObject`、`vtkObjectBase`、`vtkTypeMacro` 和对象创建路径。
- `stage202-reference-count-source-reading`：加入 `vtkReferenceCountSourceReading`，对照阅读引用计数、`Register()`、`UnRegister()`、`Delete()` 和 debug leaks 思路。
- `stage203-command-observer-source-reading`：加入 `vtkCommandObserverSourceReading`，对照阅读 `vtkCommand`、observer 列表、事件触发和 callback 分发。
- `stage204-information-source-reading`：加入 `vtkInformationSourceReading`，对照阅读 `vtkInformation`、`vtkInformationKey` 和 key-value 元信息机制。
- `stage205-executive-source-reading`：加入 `vtkExecutiveSourceReading`，对照阅读 `vtkExecutive` 的调度入口和算法执行边界。
- `stage206-algorithm-port-source-reading`：加入 `vtkAlgorithmPortSourceReading`，对照阅读 `vtkAlgorithm`、input/output port、connection 和 `vtkAlgorithmOutput`。
- `stage207-polydata-source-reading`：加入 `vtkPolyDataSourceReading`，对照阅读 `vtkPolyData` 的 points、verts、lines、polys、strips 和 attribute 入口。
- `stage208-cell-array-source-reading`：加入 `vtkCellArraySourceReading`，对照阅读 VTK 5.10.1 旧版 `vtkCellArray` 存储结构。
- `stage209-data-array-source-reading`：加入 `vtkDataArraySourceReading`，对照阅读 `vtkDataArray`、具体数组类型和 tuple/component 访问。
- `stage210-mapper-source-reading`：加入 `vtkMapperSourceReading`，对照阅读 `vtkMapper`、`vtkPolyDataMapper` 和 mapper 输入数据路径。
- `stage211-actor-property-source-reading`：加入 `vtkActorPropertySourceReading`，对照阅读 `vtkActor`、`vtkProp3D`、`vtkProperty` 的状态传递。
- `stage212-renderer-source-reading`：加入 `vtkRendererSourceReading`，对照阅读 `vtkRenderer` 的 view prop 遍历、相机、灯光和 render 入口。
- `stage213-render-window-source-reading`：加入 `vtkRenderWindowSourceReading`，对照阅读 `vtkRenderWindow`、`vtkOpenGLRenderWindow` 和平台窗口边界。
- `stage214-interactor-source-reading`：加入 `vtkInteractorSourceReading`，对照阅读 `vtkRenderWindowInteractor` 的事件循环和平台事件转发。
- `stage215-interactor-style-source-reading`：加入 `vtkInteractorStyleSourceReading`，对照阅读 `vtkInteractorStyle`、TrackballCamera 和交互动作分发。
- `stage216-picker-source-reading`：加入 `vtkPickerSourceReading`，对照阅读 `vtkPicker`、`vtkPropPicker`、`vtkCellPicker` 的拾取职责差异。
- `stage217-opengl-polydata-mapper-source-reading`：加入 `vtkOpenGLPolyDataMapperSourceReading`，对照阅读 `vtkOpenGLPolyDataMapper` 的 buffer、shader 和绘制准备路径。
- `stage218-shader-program-source-reading`：加入 `vtkShaderProgramSourceReading`，对照阅读 shader program、shader cache 和 shader replacement 入口。
- `stage219-framebuffer-source-reading`：加入 `vtkFramebufferSourceReading`，对照阅读 framebuffer object、selection pass、offscreen render 的源码入口。
- `stage220-source-reading-overview`：加入 `vtkSourceReadingOverview`，总结从 Demo 调用定位真实 VTK 类、文件和调用链的方法。
- `stage221-240`：小型 OpenGL 渲染后端成熟化，覆盖 capability、extension、attribute、uniform block、texture unit、sampler、state stack、depth/stencil、blend、render target 等主题。
- `stage241-260`：数据模型深化，覆盖 `vtkPoints`、cell array 压缩存储、id array、属性插值、point/cell data 转换、iterator、bounds、copy 和 debug dump。
- `stage261-280`：可视化算法小闭环，覆盖 threshold、mask points、decimate、smooth、transform、glyph、tube、contour、marching squares、image filter、probe 和 edges。
- `stage281-300`：教学工具、工程化和课程化收束，覆盖 stage 索引、类职责索引、VTK/OpenGL 映射、timeline viewer、bug teaching case、dashboard、PPT index 和最终阅读指南。
- `stage301-320`：真实源码对照案例，覆盖对象生命周期、observer、factory、pipeline request、render loop、OpenGL state、shader、FBO、selection 和 interactor/widget case study。
- `stage321-340`：调试和可观测性系统，覆盖 debug event、recorder、trace、timeline、object/pipeline/render graph 和 dashboard 数据模型。
- `stage341-360`：算法实验链，覆盖 statistics、mesh quality、connected components、histogram、transfer function、image/grid filter、stream tracer、calculator 和 preset。
- `stage361-380`：交互式场景编辑，覆盖 selection model、property panel、transform/translate/rotate/scale widget、editor、camera path、undo/redo 和 scripted interaction。
- `stage381-400`：课程化、验收和最终总集，覆盖 metadata、manifest、validator、all-stage build/test/report、concept index、course generator、study guide 和最终总览。

`stage221-300` 的逐项清单见 `docs/300-stage-roadmap.md`。
`stage301-400` 的逐项清单见 `docs/400-stage-roadmap.md`。

## 1-100 总览

这 100 个 stage 可以按四条主线回看：

```text
渲染主线：RenderWindow -> Renderer -> Prop/Actor -> Mapper -> OpenGL
数据主线：PolyData -> CellArray -> DataArray -> DataObject/DataSet
管线主线：Algorithm -> Executive -> Request -> Information -> Port
应用调试：Logger -> Timer -> Graph Dump -> Scene -> MiniApplication
```

如果目标是学习 VTK 对 OpenGL 的封装，建议重点阅读：

```text
stage21-30   OpenGL 后端抽象、state、buffer、VAO、shader、render pass
stage41-51   render state、viewport、坐标转换、交互事件和 widget
stage58-60   GPU 资源管理、debug logger、application shell
stage90-100  reader/scene/application/debug 的收束闭环
```

## 路线图文档

- `docs/20-stage-roadmap.md`：早期 20/40 阶段历史规划。
- `docs/100-stage-roadmap.md`：当前已完成的 1-100 阶段完整路线。
- `docs/200-stage-roadmap.md`：后续 101-200 阶段讨论规划，重点深化 OpenGL、数据集、pipeline、交互和源码阅读工具。
- `docs/300-stage-roadmap.md`：201-300 阶段规划，当前已落地 201-300，重点是源码对照、后端成熟化、算法闭环和课程化工具。
- `docs/400-stage-roadmap.md`：301-400 阶段规划，当前已落地 301-400，重点转向源码 case study、可观测性、算法实验链、交互编辑和 all-stage 课程化工具。

## PPT 文档

每个 stage 的 `docs/` 目录下都包含一份中文网页 PPT：

```text
docs/stage-ppt.html
```

这些 PPT 使用 `guizang-ppt-skill` 的瑞士国际主义风格生成，每份 10 页，用来回看当前 stage 的目标、差异、类清单、核心调用链、关键代码、测试覆盖、VTK 5.10.1 源码对照和阶段边界。

每个 `docs/assets/motion.min.js` 是网页 PPT 的本地动效兜底文件。直接用浏览器打开 `stage-ppt.html` 即可阅读。

## 整包备份

当前 `D:\VTKITK\VTK510` 已做过一次完整 zip 备份：

```text
D:\VTKITK\VTK510-backup-20260711-094308.zip
```

该压缩包放在 `VTK510` 的父目录，避免递归打包自身；已用 `7z t` 做完整性测试。

## 阅读建议

每个 stage 都包含：

```text
MiniVTK/      教学版 VTK 风格源码
Demo/         可运行的原生 3D 窗口示例
Tests/        当前阶段的最小行为测试
docs/         中文设计说明和 stage-ppt.html
CMakeLists.txt
```

建议按阶段顺序阅读。每一阶段都从上一阶段复制而来，但目录之间不共享源码，所以可以直接对比相邻 stage 的差异，观察某个 VTK 概念是如何被一步步提炼出来的。
