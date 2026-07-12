param()

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$miniRoot = Join-Path $root "VTKMiniEdu"
$baseStage = Join-Path $miniRoot "stage200-minivtk-final-overview"

$stages = @(
  @{ Num=201; Dir="stage201-vtk-object-source-reading"; Class="vtkObjectSourceReading"; Title="VTK Object Source Reading"; Topic="vtkObject 源码阅读对照"; Focus="对照阅读 vtkObject、vtkObjectBase、vtkTypeMacro 和对象创建路径。"; VtkClass="vtkObject"; SourcePath="Common/vtkObject.cxx"; Goal="理解 VTK 对象如何承载 ModifiedTime、Observer、DebugName 和对象创建语义。"; Previous="stage200 已经完成 MiniVTK 总览，本阶段开始把每个核心类映射到真实 VTK 源码。"; Next="下一阶段继续阅读引用计数和对象生命周期。" },
  @{ Num=202; Dir="stage202-reference-count-source-reading"; Class="vtkReferenceCountSourceReading"; Title="Reference Count Source Reading"; Topic="引用计数源码阅读"; Focus="对照阅读 Register、UnRegister、Delete 和 debug leaks 思路。"; VtkClass="vtkObjectBase"; SourcePath="Common/vtkObjectBase.cxx"; Goal="理解 VTK 为什么用显式引用计数管理对象生命周期。"; Previous="stage201 定位对象模型入口，本阶段深入对象生死边界。"; Next="下一阶段阅读 Command/Observer 事件机制。" },
  @{ Num=203; Dir="stage203-command-observer-source-reading"; Class="vtkCommandObserverSourceReading"; Title="Command Observer Source Reading"; Topic="Command / Observer 源码阅读"; Focus="对照阅读 vtkCommand、observer 列表、事件触发和 callback 分发。"; VtkClass="vtkCommand"; SourcePath="Common/vtkCommand.cxx"; Goal="理解 VTK 如何把对象事件和用户回调解耦。"; Previous="stage202 解释对象生命周期，本阶段解释对象之间如何发出事件。"; Next="下一阶段阅读 vtkInformation 元信息机制。" },
  @{ Num=204; Dir="stage204-information-source-reading"; Class="vtkInformationSourceReading"; Title="Information Source Reading"; Topic="vtkInformation 源码阅读"; Focus="对照阅读 vtkInformation、vtkInformationKey 和 key-value 元信息机制。"; VtkClass="vtkInformation"; SourcePath="Common/vtkInformation.cxx"; Goal="理解 pipeline request 为什么需要类型化元信息容器。"; Previous="stage203 解释事件系统，本阶段进入 pipeline 元信息。"; Next="下一阶段阅读 executive 调度入口。" },
  @{ Num=205; Dir="stage205-executive-source-reading"; Class="vtkExecutiveSourceReading"; Title="Executive Source Reading"; Topic="vtkExecutive 源码阅读"; Focus="对照阅读 vtkExecutive 的调度入口和算法执行边界。"; VtkClass="vtkExecutive"; SourcePath="Filtering/vtkExecutive.cxx"; Goal="理解 Update 如何从算法外壳进入 request 调度流程。"; Previous="stage204 解释 request 元信息，本阶段解释谁消费这些信息。"; Next="下一阶段阅读 Algorithm 输入输出端口。" },
  @{ Num=206; Dir="stage206-algorithm-port-source-reading"; Class="vtkAlgorithmPortSourceReading"; Title="Algorithm Port Source Reading"; Topic="Algorithm Port 源码阅读"; Focus="对照阅读 vtkAlgorithm、input/output port、connection 和 vtkAlgorithmOutput。"; VtkClass="vtkAlgorithm"; SourcePath="Filtering/vtkAlgorithm.cxx"; Goal="理解 source、filter、sink 为什么都能放进同一条 pipeline。"; Previous="stage205 阅读 executive，本阶段阅读它调度的算法端口模型。"; Next="下一阶段回到 vtkPolyData 数据结构。" },
  @{ Num=207; Dir="stage207-polydata-source-reading"; Class="vtkPolyDataSourceReading"; Title="PolyData Source Reading"; Topic="vtkPolyData 源码阅读"; Focus="对照阅读 points、verts、lines、polys、strips 和 attribute 入口。"; VtkClass="vtkPolyData"; SourcePath="Graphics/vtkPolyData.cxx"; Goal="理解 PolyData 为什么同时保存几何、拓扑和属性入口。"; Previous="stage206 解释 pipeline 端口，本阶段阅读最常见的数据对象。"; Next="下一阶段细看 CellArray 旧版结构。" },
  @{ Num=208; Dir="stage208-cell-array-source-reading"; Class="vtkCellArraySourceReading"; Title="Cell Array Source Reading"; Topic="vtkCellArray 源码阅读"; Focus="对照阅读 VTK 5.10.1 旧版 vtkCellArray 存储结构。"; VtkClass="vtkCellArray"; SourcePath="Common/vtkCellArray.cxx"; Goal="理解可变长度 cell connectivity 如何被压缩进一维 id 流。"; Previous="stage207 阅读 PolyData，本阶段拆出其中最容易困惑的 cell 存储。"; Next="下一阶段阅读 DataArray 类型体系。" },
  @{ Num=209; Dir="stage209-data-array-source-reading"; Class="vtkDataArraySourceReading"; Title="Data Array Source Reading"; Topic="vtkDataArray 源码阅读"; Focus="对照阅读 vtkDataArray、具体数组类型和 tuple/component 访问。"; VtkClass="vtkDataArray"; SourcePath="Common/vtkDataArray.cxx"; Goal="理解 VTK 如何用统一数组接口承载坐标、标量、法线和颜色。"; Previous="stage208 阅读 cell connectivity，本阶段阅读属性数组基础。"; Next="下一阶段阅读 mapper 输入路径。" },
  @{ Num=210; Dir="stage210-mapper-source-reading"; Class="vtkMapperSourceReading"; Title="Mapper Source Reading"; Topic="vtkMapper 源码阅读"; Focus="对照阅读 vtkMapper、vtkPolyDataMapper 和 mapper 输入数据路径。"; VtkClass="vtkMapper"; SourcePath="Rendering/vtkMapper.cxx"; Goal="理解 mapper 如何连接 VTK 数据结构和底层图形 API。"; Previous="stage209 解释数组，本阶段进入数据到渲染的边界。"; Next="下一阶段阅读 Actor 和 Property 状态传递。" },
  @{ Num=211; Dir="stage211-actor-property-source-reading"; Class="vtkActorPropertySourceReading"; Title="Actor Property Source Reading"; Topic="Actor / Property 源码阅读"; Focus="对照阅读 vtkActor、vtkProp3D、vtkProperty 的状态传递。"; VtkClass="vtkActor"; SourcePath="Rendering/vtkActor.cxx"; Goal="理解可渲染对象、三维变换和外观状态如何分层。"; Previous="stage210 阅读 mapper，本阶段阅读 mapper 的上游场景对象。"; Next="下一阶段阅读 Renderer 渲染循环。" },
  @{ Num=212; Dir="stage212-renderer-source-reading"; Class="vtkRendererSourceReading"; Title="Renderer Source Reading"; Topic="vtkRenderer 源码阅读"; Focus="对照阅读 vtkRenderer 的 view prop 遍历、相机、灯光和 render 入口。"; VtkClass="vtkRenderer"; SourcePath="Rendering/vtkRenderer.cxx"; Goal="理解 Renderer 为什么是场景组织者而不是单纯绘制函数。"; Previous="stage211 阅读 Actor/Property，本阶段阅读它们如何被场景遍历。"; Next="下一阶段阅读 RenderWindow 平台边界。" },
  @{ Num=213; Dir="stage213-render-window-source-reading"; Class="vtkRenderWindowSourceReading"; Title="Render Window Source Reading"; Topic="RenderWindow 源码阅读"; Focus="对照阅读 vtkRenderWindow、vtkOpenGLRenderWindow 和平台窗口边界。"; VtkClass="vtkRenderWindow"; SourcePath="Rendering/vtkRenderWindow.cxx"; Goal="理解窗口、上下文、缓冲交换和 Renderer 集合的职责边界。"; Previous="stage212 阅读 Renderer，本阶段阅读谁持有和驱动 Renderer。"; Next="下一阶段阅读 Interactor 事件循环。" },
  @{ Num=214; Dir="stage214-interactor-source-reading"; Class="vtkInteractorSourceReading"; Title="Interactor Source Reading"; Topic="RenderWindowInteractor 源码阅读"; Focus="对照阅读 vtkRenderWindowInteractor 的事件循环和平台事件转发。"; VtkClass="vtkRenderWindowInteractor"; SourcePath="Rendering/vtkRenderWindowInteractor.cxx"; Goal="理解平台消息如何变成 VTK 风格交互事件。"; Previous="stage213 阅读窗口层，本阶段阅读窗口事件如何进入 VTK。"; Next="下一阶段阅读 InteractorStyle 行为分发。" },
  @{ Num=215; Dir="stage215-interactor-style-source-reading"; Class="vtkInteractorStyleSourceReading"; Title="Interactor Style Source Reading"; Topic="InteractorStyle 源码阅读"; Focus="对照阅读 vtkInteractorStyle、TrackballCamera 和交互动作分发。"; VtkClass="vtkInteractorStyle"; SourcePath="Rendering/vtkInteractorStyle.cxx"; Goal="理解 VTK 为什么把事件接收和交互行为拆成两个对象。"; Previous="stage214 阅读 Interactor，本阶段阅读事件到相机动作的翻译。"; Next="下一阶段阅读 Picker 系列。" },
  @{ Num=216; Dir="stage216-picker-source-reading"; Class="vtkPickerSourceReading"; Title="Picker Source Reading"; Topic="Picker 源码阅读"; Focus="对照阅读 vtkPicker、vtkPropPicker、vtkCellPicker 的拾取职责差异。"; VtkClass="vtkPicker"; SourcePath="Rendering/vtkPicker.cxx"; Goal="理解拾取如何从 display 坐标回到 world、prop、cell 或 point。"; Previous="stage215 阅读交互行为，本阶段阅读交互如何选择对象。"; Next="下一阶段阅读 OpenGL PolyData Mapper。" },
  @{ Num=217; Dir="stage217-opengl-polydata-mapper-source-reading"; Class="vtkOpenGLPolyDataMapperSourceReading"; Title="OpenGL PolyData Mapper Source Reading"; Topic="OpenGL PolyData Mapper 源码阅读"; Focus="对照阅读 vtkOpenGLPolyDataMapper 的 buffer、shader 和绘制准备路径。"; VtkClass="vtkOpenGLPolyDataMapper"; SourcePath="Rendering/vtkOpenGLPolyDataMapper.cxx"; Goal="理解 VTK OpenGL 后端如何把 PolyData 变成 GPU 资源和 draw call。"; Previous="stage216 阅读拾取，本阶段回到 OpenGL mapper 核心。"; Next="下一阶段阅读 shader program 和 replacement。" },
  @{ Num=218; Dir="stage218-shader-program-source-reading"; Class="vtkShaderProgramSourceReading"; Title="Shader Program Source Reading"; Topic="Shader Program 源码阅读"; Focus="对照阅读 shader program、shader cache 和 shader replacement 入口。"; VtkClass="vtkShaderProgram"; SourcePath="Rendering/vtkShaderProgram.cxx"; Goal="理解 VTK 如何管理 shader 源码、编译、链接、uniform 和替换点。"; Previous="stage217 阅读 OpenGL mapper，本阶段阅读它依赖的 shader 对象。"; Next="下一阶段阅读 framebuffer 和 selection pass。" },
  @{ Num=219; Dir="stage219-framebuffer-source-reading"; Class="vtkFramebufferSourceReading"; Title="Framebuffer Source Reading"; Topic="Framebuffer 源码阅读"; Focus="对照阅读 framebuffer object、selection pass、offscreen render 的源码入口。"; VtkClass="vtkOpenGLFramebufferObject"; SourcePath="Rendering/vtkOpenGLFramebufferObject.cxx"; Goal="理解离屏渲染、选择缓冲和多 pass 为什么需要 framebuffer 抽象。"; Previous="stage218 阅读 shader，本阶段阅读渲染目标对象。"; Next="下一阶段总结源码阅读方法。" },
  @{ Num=220; Dir="stage220-source-reading-overview"; Class="vtkSourceReadingOverview"; Title="Source Reading Overview"; Topic="源码阅读总览"; Focus="总结从 Demo 调用定位真实 VTK 类、文件和调用链的方法。"; VtkClass="vtkSourceMap"; SourcePath="VTK 5.10.1 source tree"; Goal="形成从 MiniVTK 到 VTK 5.10.1 的源码阅读闭环。"; Previous="stage201-219 已覆盖对象、pipeline、数据、渲染、交互和 OpenGL 后端入口。"; Next="下一组 stage221-240 将继续成熟化 OpenGL 后端封装。" }
)

function WriteUtf8NoBom($path, $content) {
  $encoding = New-Object System.Text.UTF8Encoding($false)
  [System.IO.File]::WriteAllText($path, $content, $encoding)
}

function CopyStageBase($target) {
  if (Test-Path $target) {
    throw "Target stage already exists: $target"
  }
  New-Item -ItemType Directory -Path $target | Out-Null
  foreach ($item in Get-ChildItem $baseStage -Force) {
    if ($item.Name -eq "build-mingw") { continue }
    Copy-Item -Path $item.FullName -Destination (Join-Path $target $item.Name) -Recurse
  }
}

function MakeHeader($className, $title, $topic, $focus, $vtkClass, $sourcePath, $goal) {
@"
#ifndef ${className}_h
#define ${className}_h

#include <sstream>
#include <string>
#include <vector>

class $className
{
public:
  $className()
    : Topic("$topic")
    , VTKClass("$vtkClass")
    , SourcePath("$sourcePath")
    , Goal("$goal")
  {
    this->Steps.push_back("从 Demo 或测试中的 MiniVTK 类名出发。");
    this->Steps.push_back("在 VTK 5.10.1 中定位同名类或同职责类的头文件。");
    this->Steps.push_back("先读 public API，再读核心执行函数，不从宏和平台分支开始。");
    this->Steps.push_back("$focus");
  }

  const char* GetTopic() const { return this->Topic.c_str(); }
  const char* GetVTKClass() const { return this->VTKClass.c_str(); }
  const char* GetSourcePath() const { return this->SourcePath.c_str(); }
  const char* GetGoal() const { return this->Goal.c_str(); }

  int GetNumberOfSteps() const
  {
    return static_cast<int>(this->Steps.size());
  }

  const char* GetStep(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfSteps())
    {
      return "";
    }
    return this->Steps[static_cast<size_t>(index)].c_str();
  }

  bool MentionsClass(const char* name) const
  {
    if (!name)
    {
      return false;
    }
    return this->VTKClass == name || this->BuildSummary().find(name) != std::string::npos;
  }

  std::string BuildSummary() const
  {
    std::ostringstream os;
    os << this->Topic << "\n";
    os << "VTK class: " << this->VTKClass << "\n";
    os << "Source path: " << this->SourcePath << "\n";
    os << "Goal: " << this->Goal << "\n";
    for (size_t i = 0; i < this->Steps.size(); ++i)
    {
      os << "Step " << (i + 1) << ": " << this->Steps[i] << "\n";
    }
    return os.str();
  }

private:
  std::string Topic;
  std::string VTKClass;
  std::string SourcePath;
  std::string Goal;
  std::vector<std::string> Steps;
};

#endif
"@
}

foreach ($s in $stages) {
  $target = Join-Path $miniRoot $s.Dir
  CopyStageBase $target

  $oldTest = Join-Path $target "Tests\test_stage200.cpp"
  $newTest = Join-Path $target ("Tests\test_stage{0}.cpp" -f $s.Num)
  Move-Item -LiteralPath $oldTest -Destination $newTest

  $cmake = @"
cmake_minimum_required(VERSION 3.16)
project(MiniVTKStage$($s.Num) LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(stage$($s.Num)_tests
  Tests/test_stage$($s.Num).cpp
)
target_include_directories(stage$($s.Num)_tests PRIVATE MiniVTK)
target_link_libraries(stage$($s.Num)_tests PRIVATE opengl32 glu32 gdi32)
add_test(NAME stage$($s.Num)_tests COMMAND stage$($s.Num)_tests)

add_executable(stage$($s.Num)_demo WIN32
  Demo/main.cpp
)
target_include_directories(stage$($s.Num)_demo PRIVATE MiniVTK)
target_link_libraries(stage$($s.Num)_demo PRIVATE opengl32 glu32 gdi32)
"@
  WriteUtf8NoBom (Join-Path $target "CMakeLists.txt") $cmake

  $header = MakeHeader $s.Class $s.Title $s.Topic $s.Focus $s.VtkClass $s.SourcePath $s.Goal
  WriteUtf8NoBom (Join-Path $target ("MiniVTK\{0}.h" -f $s.Class)) $header

  $demo = @"
#include "$($s.Class).h"

#include <iostream>

int main()
{
  $($s.Class) guide;
  std::cout << "MiniVTK Stage $($s.Num) - $($s.Title)" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("$($s.VtkClass)") ? 0 : 1;
}
"@
  WriteUtf8NoBom (Join-Path $target "Demo\main.cpp") $demo

  $test = @"
#include "$($s.Class).h"

#include <iostream>
#include <string>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  int failed = 0;

  $($s.Class) guide;
  failed |= Expect(std::string(guide.GetTopic()).find("$($s.Topic)") != std::string::npos, "topic should describe this source reading stage");
  failed |= Expect(std::string(guide.GetVTKClass()) == "$($s.VtkClass)", "VTK class should match roadmap");
  failed |= Expect(std::string(guide.GetSourcePath()).find("$($s.SourcePath)") != std::string::npos, "source path should match roadmap");
  failed |= Expect(std::string(guide.GetGoal()).find("理解") != std::string::npos || std::string(guide.GetGoal()).find("形成") != std::string::npos, "goal should be Chinese teaching text");
  failed |= Expect(guide.GetNumberOfSteps() >= 4, "guide should expose at least four reading steps");
  failed |= Expect(std::string(guide.GetStep(0)).find("MiniVTK") != std::string::npos, "first step should start from MiniVTK");
  failed |= Expect(guide.MentionsClass("$($s.VtkClass)"), "summary should mention target VTK class");
  failed |= Expect(guide.BuildSummary().find("Source path") != std::string::npos, "summary should include source path");
  failed |= Expect(guide.BuildSummary().find("$($s.Focus)") != std::string::npos, "summary should include reading focus");

  return failed;
}
"@
  WriteUtf8NoBom $newTest $test

  $design = @"
# Stage $($s.Num) 设计说明：$($s.Title)

## 目标

Stage $($s.Num) 新增 `$($s.Class)`，用于记录和演示 `$($s.Topic)`。

本阶段不追求实现真实 VTK 的完整内部逻辑，而是把源码阅读入口、阅读目标和推荐步骤固化成一个可以编译、可以测试的 MiniVTK 类。

```text
MiniVTK class: $($s.Class)
VTK class:     $($s.VtkClass)
Source path:   $($s.SourcePath)
```

## 为什么这样设计

$($s.Previous)

真实 VTK 5.10.1 的源码层次较多，如果直接从完整源码开始读，很容易被宏、平台分支、兼容路径和历史包袱打断。这个阶段把阅读目标收束到一个类和一个核心源码入口，让学习者先建立最短路径。

本阶段重点：

```text
$($s.Focus)
```

## 主要类

### `$($s.Class)`

保存四类信息：

- 本阶段阅读主题。
- 对应的 VTK 5.10.1 类名。
- 推荐源码入口。
- 从 MiniVTK 反向阅读 VTK 的步骤。

它提供：

```text
GetTopic()
GetVTKClass()
GetSourcePath()
GetGoal()
GetStep()
BuildSummary()
```

这样设计的目的，是让源码阅读计划不只存在于文档里，也能被 Demo 和 Tests 使用。

## 这样设计的好处

- 每个 stage 仍然是独立目录，保持可对比。
- 源码阅读入口可以被测试验证，避免文档和代码脱节。
- Demo 可以直接输出阅读摘要，适合课堂或自学回看。
- 后续可以把这些阅读类汇总成 VTK 5.10.1 源码导航表。

## 使用的方法

- **源码阅读类**：用一个小类保存主题、VTK 类名、路径和步骤。
- **中文教学文档**：把为什么读、读哪里、怎么读写清楚。
- **最小测试**：验证主题、类名、路径、步骤和摘要输出。
- **独立 stage 快照**：继续沿用 1-200 的物理独立目录策略。

## 推荐阅读顺序

先看：

```text
Demo/main.cpp
MiniVTK/$($s.Class).h
Tests/test_stage$($s.Num).cpp
```

再回到 VTK 5.10.1 源码中查找：

```text
$($s.SourcePath)
```

## 本阶段边界

本阶段只建立 `$($s.Topic)` 的阅读入口，不实现真实 VTK 的完整内部行为。

$($s.Next)
"@
  WriteUtf8NoBom (Join-Path $target "docs\design.md") $design

  Write-Host "created $($s.Dir)"
}
