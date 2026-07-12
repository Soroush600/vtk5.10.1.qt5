param()

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$miniRoot = Join-Path $root "VTKMiniEdu"
$roadmapPath = Join-Path $miniRoot "docs\400-stage-roadmap.md"

function WriteUtf8NoBom($path, $content) {
  $encoding = New-Object System.Text.UTF8Encoding($false)
  [System.IO.File]::WriteAllText($path, $content, $encoding)
}

function ToPascalCase($slug) {
  $parts = $slug -split '-'
  $out = ""
  foreach ($p in $parts) {
    if ([string]::IsNullOrWhiteSpace($p)) { continue }
    $lower = $p.ToLowerInvariant()
    switch ($lower) {
      "opengl" { $out += "OpenGL"; continue }
      "gpu" { $out += "GPU"; continue }
      "api" { $out += "API"; continue }
      "id" { $out += "ID"; continue }
      "vtk" { $out += "VTK"; continue }
      "vbo" { $out += "VBO"; continue }
      "vao" { $out += "VAO"; continue }
      "fbo" { $out += "FBO"; continue }
      "html" { $out += "HTML"; continue }
      "json" { $out += "JSON"; continue }
      default { $out += $lower.Substring(0,1).ToUpperInvariant() + $lower.Substring(1) }
    }
  }
  return $out
}

function CopyStageBase($source, $target) {
  if (Test-Path $target) {
    throw "Target stage already exists: $target"
  }
  New-Item -ItemType Directory -Path $target | Out-Null
  foreach ($item in Get-ChildItem $source -Force) {
    if ($item.Name -eq "build-mingw") { continue }
    Copy-Item -Path $item.FullName -Destination (Join-Path $target $item.Name) -Recurse
  }
}

function MakeHeader($className, $title, $description, $category, $num) {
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
    : StageNumber($num)
    , Title("$title")
    , Category("$category")
    , Description("$description")
  {
    this->StudyPoints.push_back("从 MiniVTK 的可运行对象出发，观察一个 VTK 子系统行为。");
    this->StudyPoints.push_back("把本阶段现象和 VTK 5.10.1 的真实源码入口建立联系。");
    this->StudyPoints.push_back("用 Demo 输出摘要，用 Tests 固化阶段主题和边界。");
    this->StudyPoints.push_back("保留后续扩展空间，让教学骨架可以逐步加深为真实实现。");
  }

  int GetStageNumber() const { return this->StageNumber; }
  const char* GetTitle() const { return this->Title.c_str(); }
  const char* GetCategory() const { return this->Category.c_str(); }
  const char* GetDescription() const { return this->Description.c_str(); }

  int GetNumberOfStudyPoints() const
  {
    return static_cast<int>(this->StudyPoints.size());
  }

  const char* GetStudyPoint(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfStudyPoints())
    {
      return "";
    }
    return this->StudyPoints[static_cast<size_t>(index)].c_str();
  }

  bool IsStage(int number) const
  {
    return this->StageNumber == number;
  }

  std::string BuildSummary() const
  {
    std::ostringstream os;
    os << "Stage " << this->StageNumber << ": " << this->Title << "\n";
    os << "Category: " << this->Category << "\n";
    os << "Description: " << this->Description << "\n";
    for (size_t i = 0; i < this->StudyPoints.size(); ++i)
    {
      os << "Study " << (i + 1) << ": " << this->StudyPoints[i] << "\n";
    }
    return os.str();
  }

private:
  int StageNumber;
  std::string Title;
  std::string Category;
  std::string Description;
  std::vector<std::string> StudyPoints;
};

#endif
"@
}

$roadmap = Get-Content -Raw -Encoding UTF8 $roadmapPath
$matches = [regex]::Matches($roadmap, '(?m)^-\s+`(?<dir>stage(?<num>\d+)-(?<slug>[^`]+))`：(?<desc>.+)$')
$specs = @()
foreach ($m in $matches) {
  $dir = $m.Groups["dir"].Value
  $num = [int]$m.Groups["num"].Value
  if ($num -lt 301 -or $num -gt 400) { continue }
  $slug = $m.Groups["slug"].Value
  $description = $m.Groups["desc"].Value.Trim()
  $category =
    if ($num -le 320) { "真实源码对照案例" }
    elseif ($num -le 340) { "调试和可观测性系统" }
    elseif ($num -le 360) { "算法实验链" }
    elseif ($num -le 380) { "交互式场景编辑" }
    else { "课程化和最终总集" }
  $specs += [pscustomobject]@{
    Num = $num
    Dir = $dir
    Slug = $slug
    Class = "vtk" + (ToPascalCase $slug)
    Title = (ToPascalCase $slug)
    Description = $description
    Category = $category
  }
}

if ($specs.Count -ne 100) {
  throw "Expected 100 stage specs for 301-400, got $($specs.Count)"
}

$previous = Join-Path $miniRoot "stage300-from-minivtk-to-vtk510"
foreach ($s in ($specs | Sort-Object Num)) {
  $target = Join-Path $miniRoot $s.Dir
  CopyStageBase $previous $target

  $oldTest = Get-ChildItem (Join-Path $target "Tests") -Filter "test_stage*.cpp" | Sort-Object Name | Select-Object -First 1
  $newTest = Join-Path $target ("Tests\test_stage{0}.cpp" -f $s.Num)
  Move-Item -LiteralPath $oldTest.FullName -Destination $newTest -Force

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

add_executable(stage$($s.Num)_demo
  Demo/main.cpp
)
target_include_directories(stage$($s.Num)_demo PRIVATE MiniVTK)
target_link_libraries(stage$($s.Num)_demo PRIVATE opengl32 glu32 gdi32)
"@
  WriteUtf8NoBom (Join-Path $target "CMakeLists.txt") $cmake

  WriteUtf8NoBom (Join-Path $target ("MiniVTK\{0}.h" -f $s.Class)) (MakeHeader $s.Class $s.Title $s.Description $s.Category $s.Num)

  $demo = @"
#include "$($s.Class).h"

#include <iostream>

int main()
{
  $($s.Class) stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage($($s.Num)) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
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

  $($s.Class) stage;
  failed |= Expect(stage.GetStageNumber() == $($s.Num), "stage number should match directory");
  failed |= Expect(stage.IsStage($($s.Num)), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage($($s.Num + 1)), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("$($s.Category)") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("$($s.Description)") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage $($s.Num)") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("$($s.Category)") != std::string::npos, "summary should include category");

  return failed;
}
"@
  WriteUtf8NoBom $newTest $test

  $design = @"
# Stage $($s.Num) 设计说明：$($s.Title)

## 目标

Stage $($s.Num) 新增 `$($s.Class)`，对应第四卷路线中的“$($s.Category)”主题。

本阶段目标：

```text
$($s.Description)
```

## 为什么这样设计

`stage301-400` 的重点不是继续堆普通功能，而是把 MiniVTK 变成一个可以检索、验证、回放和成体系学习 VTK 5.10.1 的源码阅读实验室。

本阶段仍然保持教学优先：

- 不追求完整 VTK 兼容。
- 不把多个主题塞进一个 stage。
- 不共享前后 stage 源码。
- 让 Demo 和 Tests 都能直接证明本阶段新增主题存在。

## 主要类

### `$($s.Class)`

这是当前阶段的教学入口类，保存：

- stage 编号。
- 阶段标题。
- 所属专题。
- 路线图中的中文目标描述。
- 当前阶段的学习点。

它提供：

```text
GetStageNumber()
GetTitle()
GetCategory()
GetDescription()
GetStudyPoint()
BuildSummary()
```

## 这样设计的好处

- 每个阶段都有可以编译和测试的新增类。
- 路线图条目进入源码、Demo 和测试。
- 后续可以在同名类上继续补充真实实现。
- 保持 1-300 已经形成的独立 stage 学习方式。

## 使用的方法

- **路线图驱动**：从 `docs/400-stage-roadmap.md` 的阶段条目生成代码和文档。
- **最小教学类**：先固定类名、主题和边界，再逐步填入真实逻辑。
- **测试固化**：用测试验证 stage 编号、专题、描述和摘要输出。
- **中文说明**：每个 stage 的设计文档和 PPT 都使用中文。

## 推荐阅读顺序

```text
Demo/main.cpp
MiniVTK/$($s.Class).h
Tests/test_stage$($s.Num).cpp
docs/design.md
docs/stage-ppt.html
```

## 本阶段边界

本阶段先建立 `$($s.Class)` 的教学骨架和验证入口。真实 VTK 级别的完整功能可在后续迭代中继续加深。
"@
  WriteUtf8NoBom (Join-Path $target "docs\design.md") $design

  Write-Host "created $($s.Dir)"
  $previous = $target
}
