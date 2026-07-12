# MiniVTK 400 阶段学习路线

## 定位

`stage01-300` 已经把 MiniVTK 推进为一个可运行、可测试、可对照 VTK 5.10.1 源码阅读的教学型 3D 框架。

如果继续推进到 `stage400`，第四卷不应继续简单增加概念清单，而应转向：

```text
从教学骨架走向“可研究 VTK 子系统行为”的实验平台。
```

到 `stage400`，MiniVTK 的定位应变成：

```text
一个用于学习 VTK 5.10.1 的源码阅读实验室：
既有简化实现，也有调试观测、算法实验、交互编辑和课程化索引。
```

它仍然不追求完整 VTK 兼容，但应能系统演示：

```text
对象模型如何管理生命周期
pipeline 如何调度、缓存、失效、streaming
OpenGL 后端如何管理状态、资源、pass、debug
数据模型和 filter 如何形成可视化算法链
交互系统如何从事件、picker、widget 到 scene editing
测试、性能、回归、源码对照如何支撑长期学习
```

## 设计原则

继续保持现有约束：

```text
源码少 > 功能完整
每个 stage 只新增一个主要概念
每个 stage 独立目录，不共享源码
文档统一使用中文
Demo / Tests / docs / PPT 随 stage 保持独立
类名、文件名、职责边界尽量贴近 VTK
内部实现允许为了教学目的大幅简化
```

第四卷的重点是“可观察、可回放、可检索、可课程化”：

```text
源码阅读 case study
统一调试事件和 timeline
算法实验链
交互式场景编辑
all-stage 构建、测试、报告和课程索引
```

## 总体分段

```text
stage301-320  真实源码对照案例
stage321-340  调试和可观测性系统
stage341-360  更完整的算法实验链
stage361-380  交互式场景编辑和工具化
stage381-400  课程化、验收和最终总集
```

当前进度：

```text
stage301-400  已落地：每个阶段包含独立 MiniVTK 源码、Demo、Tests、中文 design.md 和中文 stage-ppt.html。
```

推荐实施优先级：

```text
第一优先级：stage301-320  源码 case study
第二优先级：stage381-400  课程化和 all-stage 工具
第三优先级：stage321-340  可观测性
第四优先级：stage341-360  算法实验链
第五优先级：stage361-380  交互编辑
```

原因是现在已经有 300 个 stage，接下来最需要的不是更多类，而是让学习者能够检索、验证、回放和成体系地学习。

## Stage 301-320：真实源码对照案例

这一段把 `stage201-220` 的源码阅读入口升级为可讲解的 case study。每个阶段聚焦一个真实 VTK 子系统调用链，说明“从 MiniVTK 现象如何读到真实 VTK 源码”。

- `stage301-vtk-object-lifecycle-case-study`：围绕对象创建、引用计数、ModifiedTime 和销毁路径构造 `vtkObject` 生命周期案例。
- `stage302-observer-event-propagation-case-study`：围绕 `AddObserver()`、`InvokeEvent()` 和 callback 执行顺序构造事件传播案例。
- `stage303-object-factory-creation-path-case-study`：围绕 `vtkObjectFactory`、`New()` 和平台实现类选择构造对象工厂案例。
- `stage304-pipeline-update-call-stack-case-study`：围绕 `Update()`、executive 和 `RequestData()` 构造 pipeline 调用栈案例。
- `stage305-request-information-case-study`：围绕 `REQUEST_INFORMATION` 的元信息产生和传播构造案例。
- `stage306-request-update-extent-case-study`：围绕 `REQUEST_UPDATE_EXTENT`、whole extent 和 update extent 构造案例。
- `stage307-request-data-case-study`：围绕 `REQUEST_DATA`、输入拉取和输出生成构造案例。
- `stage308-mapper-pull-data-case-study`：围绕 mapper 触发上游更新、缓存判断和数据获取构造案例。
- `stage309-renderer-render-loop-case-study`：围绕 renderer 遍历 props、camera、light 和 pass 构造渲染循环案例。
- `stage310-render-window-context-case-study`：围绕 render window 创建上下文、管理 renderer 和 swap buffers 构造案例。
- `stage311-opengl-state-cache-case-study`：围绕 OpenGL state cache 避免重复状态设置构造案例。
- `stage312-vbo-vao-build-case-study`：围绕 PolyData 顶点展开、VBO 上传和 VAO attribute 绑定构造案例。
- `stage313-shader-replacement-case-study`：围绕 shader 模板、替换点和最终源码生成构造案例。
- `stage314-uniform-update-case-study`：围绕 camera matrix、property、light 和 texture uniform 更新构造案例。
- `stage315-texture-upload-case-study`：围绕 texture object 创建、像素上传、unit 绑定和释放构造案例。
- `stage316-fbo-offscreen-render-case-study`：围绕 FBO、color/depth attachment 和 readback 构造离屏渲染案例。
- `stage317-hardware-selection-case-study`：围绕 selection pass、颜色 id 编码和像素解码构造硬件选择案例。
- `stage318-interactor-event-loop-case-study`：围绕平台消息、interactor、observer 和 style 分发构造事件循环案例。
- `stage319-widget-representation-case-study`：围绕 widget、representation、picker 和 actor 同步构造 widget 案例。
- `stage320-vtk-source-case-studies-overview`：汇总 301-319 的真实源码对照案例，形成第四卷源码阅读入口。

完成后，MiniVTK 会从“源码地图”升级为“源码阅读教程”。

## Stage 321-340：调试和可观测性系统

这一段建立统一调试事件系统，让 MiniVTK 能回答“刚才发生了什么”。

- `stage321-unified-debug-event`：定义统一 debug event 数据结构，包含时间、类别、对象、阶段和消息。
- `stage322-debug-event-recorder`：加入 debug event recorder，按顺序记录对象、pipeline、render、interaction 事件。
- `stage323-object-lifetime-recorder`：记录对象创建、引用计数变化、销毁和潜在泄漏。
- `stage324-pipeline-request-recorder`：记录 pipeline request 进入、转发、执行和完成。
- `stage325-render-pass-recorder`：记录 render pass 执行顺序、耗时和目标 framebuffer。
- `stage326-opengl-state-recorder`：记录 OpenGL state 修改、跳过和恢复。
- `stage327-gpu-resource-recorder`：记录 buffer、texture、shader、FBO 的创建、上传、绑定和释放。
- `stage328-interaction-event-recorder`：记录鼠标、键盘、style 和 widget 的事件处理链。
- `stage329-selection-event-recorder`：记录 picker、hardware selector、selection node 和 highlight 的选择过程。
- `stage330-debug-trace-merger`：把多个 recorder 的事件合并为统一时间线。
- `stage331-debug-trace-json-writer`：把 debug trace 输出为 JSON，供外部工具读取。
- `stage332-debug-trace-text-writer`：把 debug trace 输出为中文文本报告，便于课堂讲解。
- `stage333-debug-trace-replay-lite`：加入轻量 replay，按事件顺序回放核心状态变化。
- `stage334-event-timeline-model`：建立事件时间线模型，支持按类别、对象和阶段过滤。
- `stage335-timeline-html-report`：生成单文件 HTML 时间线报告。
- `stage336-object-graph-report`：生成对象引用和所有权关系图报告。
- `stage337-pipeline-graph-report`：生成 pipeline 节点、端口、request 和耗时报告。
- `stage338-render-graph-report`：生成 renderer、pass、mapper、GPU resource 的渲染图报告。
- `stage339-debug-dashboard-data-model`：汇总 timeline、object graph、pipeline graph 和 render graph 的 dashboard 数据模型。
- `stage340-observability-overview`：总结 MiniVTK 可观测性系统，说明它如何辅助阅读 VTK 源码。

完成后，MiniVTK 可以从“行为结果”进一步解释“行为过程”。

## Stage 341-360：更完整的算法实验链

这一段把 filter 从单点能力推进为可组合的可视化算法实验链。

- `stage341-polydata-statistics`：统计 PolyData 点数、cell 数、边数、bounds、标量范围和平均边长。
- `stage342-mesh-quality-lite`：加入简化 mesh quality，计算三角形面积、长宽比和退化单元数量。
- `stage343-connected-components-lite`：加入连通区域提取，按拓扑邻接给 cell 分配 region id。
- `stage344-region-extraction-lite`：按 region id 提取某个连通区域为新的 PolyData。
- `stage345-scalar-histogram`：生成标量直方图，辅助理解 lookup table 和 threshold。
- `stage346-scalar-range-inspector`：检查 point/cell scalar 范围、空数组和异常值。
- `stage347-lookup-table-presets`：加入多组教学版 lookup table preset。
- `stage348-color-transfer-function-lite`：加入简化颜色传递函数，支持多个控制点线性插值。
- `stage349-opacity-transfer-function-lite`：加入简化透明度传递函数，服务 volume 和 overlay 教学。
- `stage350-image-histogram`：为 ImageData 生成灰度或标量直方图。
- `stage351-image-contour-overlay`：把 image contour 结果作为 overlay polyline 显示。
- `stage352-image-volume-sampling-lite`：加入轻量体采样说明类，解释 ray step 和 sample 过程。
- `stage353-structured-grid-slicing`：对 structured grid 生成 i/j/k 切片。
- `stage354-unstructured-grid-surface-extraction`：从 unstructured grid 提取外表面三角形。
- `stage355-probe-line-filter`：沿一条线采样 image/grid 标量，输出 polyline 和采样数组。
- `stage356-stream-tracer-lite`：加入轻量流线追踪，解释向量场积分过程。
- `stage357-vector-glyph-filter`：把向量属性转成方向 glyph。
- `stage358-calculator-filter-lite`：加入简化 calculator，用预设表达式生成新标量。
- `stage359-algorithm-chain-preset`：定义常见算法链 preset，例如 clean -> normals -> color -> mapper。
- `stage360-visualization-algorithm-lab-overview`：总结算法实验链的输入、输出、属性和 pipeline 关系。

完成后，MiniVTK 会拥有一套小型可视化算法实验室。

## Stage 361-380：交互式场景编辑和工具化

这一段让原生窗口不只是展示，而能做轻量交互编辑。

- `stage361-scene-selection-model`：建立 scene selection model，统一保存当前选中 renderer、actor、cell 和 point。
- `stage362-selected-actor-property-panel-model`：建立选中 Actor 的属性面板数据模型。
- `stage363-transform-gizmo-lite`：加入简化 transform gizmo，表达三轴平移/旋转/缩放工具入口。
- `stage364-translate-widget`：加入 translate widget，拖动对象沿屏幕或世界轴平移。
- `stage365-rotate-widget`：加入 rotate widget，拖动对象绕轴旋转。
- `stage366-scale-widget`：加入 scale widget，拖动对象缩放。
- `stage367-clipping-plane-editor`：加入裁剪平面编辑器，修改 plane origin/normal 并同步 clip filter。
- `stage368-scalar-range-editor`：加入标量范围编辑器，修改 mapper scalar range。
- `stage369-lookup-table-editor`：加入 lookup table 编辑器，选择 preset 或修改颜色点。
- `stage370-camera-path-recorder`：记录相机路径关键帧。
- `stage371-camera-path-playback`：按关键帧回放相机路径。
- `stage372-scene-undo-command`：加入 scene undo command，保存一次可撤销操作。
- `stage373-scene-redo-command`：加入 scene redo command，恢复被撤销的操作。
- `stage374-scene-command-stack`：管理 undo/redo 命令栈。
- `stage375-scene-object-tree`：生成 renderer、actor、mapper、data 的 scene tree。
- `stage376-scene-save-with-edits`：保存数据文件、相机、属性和编辑操作结果。
- `stage377-scene-load-with-edits`：加载带编辑结果的 scene 文件。
- `stage378-scripted-interaction-test`：用脚本描述交互动作并执行测试。
- `stage379-viewer-tool-mode-switch`：在相机、选择、平移、旋转、缩放、裁剪等工具模式间切换。
- `stage380-interactive-viewer-lab-overview`：总结交互式 viewer 实验台的组件关系。

完成后，MiniVTK 会变成一个轻量交互式 VTK viewer 实验台。

## Stage 381-400：课程化、验收和最终总集

这一段把 400 节变成真正能长期维护和学习的课程工程。

- `stage381-stage-metadata-schema`：定义 stage metadata schema，描述编号、标题、专题、依赖、产物和验证命令。
- `stage382-stage-manifest-generator`：扫描所有 stage 生成 manifest。
- `stage383-stage-dependency-validator`：验证 stage 依赖是否连续、是否缺失关键目录。
- `stage384-stage-docs-validator`：验证每个 stage 的中文 design.md 是否包含目标、设计、好处、方法和边界。
- `stage385-stage-ppt-validator-wrapper`：封装 PPT 校验器，批量检查所有 stage 的中文 PPT。
- `stage386-all-stage-cmake-generator`：生成 all-stage CMake 聚合工程。
- `stage387-all-stage-build-runner`：批量构建所有 stage 的测试目标。
- `stage388-all-stage-test-runner`：批量运行所有 stage 的测试并收集结果。
- `stage389-all-stage-report-generator`：生成 all-stage 构建、测试、PPT 和文档报告。
- `stage390-source-reading-index-generator`：生成 VTK 5.10.1 源码阅读索引。
- `stage391-opengl-wrapper-index-generator`：生成 OpenGL 封装对象索引。
- `stage392-pipeline-concept-index-generator`：生成 pipeline 概念索引。
- `stage393-data-model-concept-index-generator`：生成数据模型概念索引。
- `stage394-interaction-concept-index-generator`：生成交互系统概念索引。
- `stage395-algorithm-concept-index-generator`：生成可视化算法概念索引。
- `stage396-course-chapter-generator`：按专题生成课程章节目录。
- `stage397-course-exercise-generator`：为每个专题生成练习题和源码阅读任务。
- `stage398-final-architecture-diagrams`：生成最终架构图数据和说明。
- `stage399-minivtk-400-page-study-guide`：生成 MiniVTK 400 阶段学习指南。
- `stage400-final-overview-minivtk-reading-laboratory`：最终总览：MiniVTK 作为 VTK 源码阅读实验室。

完成后，MiniVTK 不只是 400 个目录，而是一套可索引、可验证、可展示、可复习的课程工程。

## 到 Stage 400 的能力边界

到 `stage400`，MiniVTK 应达到：

```text
能按源码案例阅读 VTK 5.10.1 关键子系统
能记录和回放对象、pipeline、render、OpenGL、interaction 事件
能组织小型可视化算法实验链
能进行轻量场景编辑和 scripted interaction 测试
能批量验证 stage 结构、文档、PPT、构建和测试
能生成课程章节、练习、索引和最终学习指南
```

仍然明确不做：

```text
完整 VTK ABI/API 兼容
完整 GUI 应用框架
完整工业级可视化算法库
完整跨平台渲染后端
完整 wrapping / module / packaging 系统
```

## 阅读收益

如果目标是学习 VTK 源码阅读方法，重点阅读：

```text
stage301-320
stage390
stage399-400
```

如果目标是学习调试和可观测性，重点阅读：

```text
stage321-340
stage381-389
```

如果目标是学习可视化算法组合，重点阅读：

```text
stage341-360
stage392-395
```

如果目标是学习交互式 viewer 工具，重点阅读：

```text
stage361-380
stage378-379
```

## 结论

`stage01-100` 是第一卷：建立一个能运行、能渲染、能走基础 pipeline 的教学骨架。

`stage101-200` 是第二卷：把这个骨架变成 VTK 核心源码阅读的缩小模型。

`stage201-300` 是第三卷：把 MiniVTK 变成源码阅读课程、调试实验台和 OpenGL 封装研究模型。

`stage301-400` 应该是第四卷：把 MiniVTK 变成 VTK 5.10.1 源码阅读实验室。

第四卷的最终价值不是继续堆功能，而是让学习者可以检索、验证、回放和成体系地学习 VTK 的核心子系统。
