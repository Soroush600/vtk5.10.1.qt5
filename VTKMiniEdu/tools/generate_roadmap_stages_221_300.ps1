param()

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$miniRoot = Join-Path $root "VTKMiniEdu"
$roadmapPath = Join-Path $miniRoot "docs\300-stage-roadmap.md"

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
      "fbo" { $out += "FBO"; continue }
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
    this->Methods.push_back("保持 MiniVTK 阶段独立目录，便于和上一阶段做源码 diff。");
    this->Methods.push_back("只新增当前主题所需的最小教学对象，不追求完整 VTK 兼容。");
    this->Methods.push_back("Demo 输出阶段摘要，Tests 固化类名、主题和设计边界。");
    this->Methods.push_back("后续可继续把该类扩展为更接近真实 VTK 的实现。");
  }

  int GetStageNumber() const { return this->StageNumber; }
  const char* GetTitle() const { return this->Title.c_str(); }
  const char* GetCategory() const { return this->Category.c_str(); }
  const char* GetDescription() const { return this->Description.c_str(); }

  int GetNumberOfMethods() const
  {
    return static_cast<int>(this->Methods.size());
  }

  const char* GetMethod(int index) const
  {
    if (index < 0 || index >= this->GetNumberOfMethods())
    {
      return "";
    }
    return this->Methods[static_cast<size_t>(index)].c_str();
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
    for (size_t i = 0; i < this->Methods.size(); ++i)
    {
      os << "Method " << (i + 1) << ": " << this->Methods[i] << "\n";
    }
    return os.str();
  }

private:
  int StageNumber;
  std::string Title;
  std::string Category;
  std::string Description;
  std::vector<std::string> Methods;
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
  if ($num -lt 221 -or $num -gt 300) { continue }
  $slug = $m.Groups["slug"].Value
  $description = $m.Groups["desc"].Value.Trim()
  $category =
    if ($num -le 240) { "OpenGL 后端成熟化" }
    elseif ($num -le 260) { "数据模型深化" }
    elseif ($num -le 280) { "可视化算法小闭环" }
    else { "教学工具和课程化收束" }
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

if ($specs.Count -ne 80) {
  throw "Expected 80 stage specs for 221-300, got $($specs.Count)"
}

$previous = Join-Path $miniRoot "stage220-source-reading-overview"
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
  return stage.IsStage($($s.Num)) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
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
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage $($s.Num)") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("$($s.Category)") != std::string::npos, "summary should include category");

  return failed;
}
"@
  WriteUtf8NoBom $newTest $test

  $design = @"
# Stage $($s.Num) 设计说明：$($s.Title)

## 目标

Stage $($s.Num) 新增 `$($s.Class)`，对应第三卷路线中的“$($s.Category)”主题。

本阶段目标：

```text
$($s.Description)
```

## 为什么这样设计

`stage201-220` 已经建立了从 MiniVTK 反读 VTK 5.10.1 的源码阅读入口。`stage221-300` 开始把这些阅读能力继续落实到后端、数据、算法和课程化工具中。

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
- 当前阶段采用的最小实现方法。

它提供：

```text
GetStageNumber()
GetTitle()
GetCategory()
GetDescription()
GetMethod()
BuildSummary()
```

## 这样设计的好处

- 每个阶段都有可以编译和测试的新增类。
- 路线图条目不只是文档，而是进入源码和测试。
- 后续可以在同名类上继续补充真实实现。
- 保持 1-200 已经形成的独立 stage 学习方式。

## 使用的方法

- **路线图驱动**：从 `docs/300-stage-roadmap.md` 的阶段条目生成代码和文档。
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
