param(
  [int]$Start = 1,
  [int]$End = 200
)

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$miniRoot = Join-Path $root "VTKMiniEdu"
$templatePath = "C:\Users\winston\.codex\skills\guizang-ppt-skill\assets\template-swiss.html"
$template = Get-Content -Raw -Encoding UTF8 $templatePath

function HtmlEscape([string]$s) {
  if ([string]::IsNullOrWhiteSpace($s)) { return "" }
  return [System.Net.WebUtility]::HtmlEncode(($s -replace "`r", "")).Trim()
}

function Compact([string]$s, [int]$max = 130) {
  $t = (($s -replace "`r", "") -replace "\s+", " ").Trim()
  if ($t.Length -le $max) { return $t }
  return $t.Substring(0, $max - 1) + "..."
}

function SectionText([string]$text, [string]$heading) {
  $pattern = "(?ms)^##\s+" + [regex]::Escape($heading) + "\s*$\n(?<body>.*?)(?=^##\s+|\z)"
  $m = [regex]::Match($text, $pattern)
  if ($m.Success) { return $m.Groups["body"].Value.Trim() }
  return ""
}

function FirstParagraph([string]$text, [int]$max = 140) {
  $clean = $text -replace '(?ms)```.*?```', " "
  $clean = $clean -replace '(?m)^\s*[-*]\s+', ""
  $clean = $clean -replace "`r", ""
  $parts = $clean -split "\n\s*\n"
  foreach ($p in $parts) {
    $c = Compact $p $max
    if ($c.Length -gt 0) { return $c }
  }
  return "本阶段围绕一个最小但完整的 VTK 风格能力展开，便于从源码直接追踪到 OpenGL 调用。"
}

function BulletsFromText([string]$text, [int]$count = 4, [int]$max = 76) {
  $items = @()
  foreach ($line in (($text -replace "`r", "") -split "`n")) {
    if ($line -match "^\s*[-*]\s+(.*)$") {
      $items += (Compact $Matches[1] $max)
    }
  }
  if ($items.Count -eq 0) {
    $sentences = (($text -replace "`r", " ") -split "[。；;]")
    foreach ($s in $sentences) {
      $c = Compact $s $max
      if ($c.Length -gt 8) { $items += $c }
    }
  }
  return @($items | Select-Object -First $count)
}

function GetIncludes([string]$main) {
  $items = @()
  foreach ($m in [regex]::Matches($main, '#include\s+"([^"]+)"')) {
    $items += $m.Groups[1].Value
  }
  return @($items | Select-Object -Unique)
}

function GetKeyCalls([string]$main) {
  $names = @("SetInputData", "SetMapper", "AddActor", "SetRenderer", "Initialize", "Start", "Render", "Update", "ResetCamera", "SetViewAngle", "ParallelProjectionOn", "SetParallelScale", "SetPosition", "SetFocalPoint", "SetColor", "SetOpacity", "SetRepresentationToWireframe", "RotateX", "RotateY", "RotateZ", "Pick")
  $hits = @()
  foreach ($n in $names) {
    if ($main -match [regex]::Escape($n)) { $hits += $n }
  }
  return @($hits | Select-Object -First 8)
}

function ListHtml($items) {
  if (!$items -or $items.Count -eq 0) { return "<li>本阶段没有提取到可列出的条目。</li>" }
  return (($items | ForEach-Object { "<li>" + (HtmlEscape $_) + "</li>" }) -join "`n")
}

function CardHtml($items, [int]$count = 4) {
  $out = @()
  $i = 1
  foreach ($item in ($items | Select-Object -First $count)) {
    $out += @"
<div class="fc-col">
  <div class="t-meta">— $("{0:00}" -f $i) / POINT</div>
  <div style="font-size:max(22px,1.65vw);font-weight:400;line-height:1.18;letter-spacing:-.01em">$(HtmlEscape (Compact $item 32))</div>
  <p class="body-sm">$(HtmlEscape (Compact $item 90))</p>
</div>
"@
    $i++
  }
  while ($i -le $count) {
    $out += @"
<div class="fc-col">
  <div class="t-meta">— $("{0:00}" -f $i) / POINT</div>
  <div style="font-size:max(22px,1.65vw);font-weight:400;line-height:1.18">源码阅读点</div>
  <p class="body-sm">保持最小职责边界，从 Demo 调用一路追踪到 MiniVTK 类实现。</p>
</div>
"@
    $i++
  }
  return ($out -join "`n")
}

$allStages = foreach ($dir in Get-ChildItem $miniRoot -Directory) {
  $m = [regex]::Match($dir.Name, '^stage(\d{2,3})-')
  if ($m.Success) {
    [pscustomobject]@{
      Dir = $dir
      Num = [int]$m.Groups[1].Value
    }
  }
}

$stages = $allStages |
  Where-Object { $_.Num -ge $Start -and $_.Num -le $End } |
  Sort-Object Num

foreach ($stage in $stages) {
  $stageDir = $stage.Dir
  $num = $stage.Num
  $designPath = Join-Path $stageDir.FullName "docs\design.md"
  $mainPath = Join-Path $stageDir.FullName "Demo\main.cpp"
  $testsPath = Join-Path $stageDir.FullName "Tests"
  $miniPath = Join-Path $stageDir.FullName "MiniVTK"

  $design = if (Test-Path $designPath) { Get-Content -Raw -Encoding UTF8 $designPath } else { "" }
  $main = if (Test-Path $mainPath) { Get-Content -Raw -Encoding UTF8 $mainPath } else { "" }
  $titleMatch = [regex]::Match($design, '^#\s+Stage\s+\d+\s+设计说明：(.+)$', 'Multiline')
  $title = if ($titleMatch.Success) { $titleMatch.Groups[1].Value.Trim() } else { $stage.Name }
  $goal = SectionText $design "目标"
  $why = SectionText $design "为什么这样设计"
  $benefits = SectionText $design "这样设计的好处"
  $methods = SectionText $design "使用的方法"
  $boundary = SectionText $design "本阶段边界"
  $classes = @(Get-ChildItem $miniPath -Filter *.h -ErrorAction SilentlyContinue | Sort-Object Name | ForEach-Object { $_.BaseName })
  $includes = GetIncludes $main
  $calls = GetKeyCalls $main
  $testLines = @()
  if (Test-Path $testsPath) {
    foreach ($tf in Get-ChildItem $testsPath -Filter *.cpp) {
      foreach ($m in [regex]::Matches((Get-Content -Raw -Encoding UTF8 $tf.FullName), 'std::cerr\s*<<\s*"([^"]+)"')) {
        $testLines += (Compact $m.Groups[1].Value 72)
      }
    }
  }
  if ($testLines.Count -eq 0) { $testLines = @("验证 Demo 依赖的核心对象可以构造、连接并完成最小行为。") }

  $prevNote = if ($num -eq 1) { "起点阶段：直接建立 Source、Mapper、Actor、Renderer、RenderWindow 的最短链路。" } else { "在上一阶段的最小框架上，只加入一个新的 VTK 概念，保持每次演进可读、可回退、可对照。" }
  $goalLead = FirstParagraph $goal 150
  $whyLead = FirstParagraph $why 150
  $benefitItems = BulletsFromText $benefits 4 78
  $methodItems = BulletsFromText $methods 6 70
  if ($benefitItems.Count -eq 0) { $benefitItems = @("源码量保持可读，方便按类职责逐层追踪。", "每个阶段只引入一个主要概念，降低对照 VTK 源码的成本。") }
  if ($methodItems.Count -eq 0) { $methodItems = @("保留 VTK 风格命名和对象关系。", "把平台、数据、渲染、交互职责拆开。", "用 Demo 驱动阅读路径。", "用 Tests 固化阶段行为。") }
  $boundaryLead = if ($boundary) { FirstParagraph $boundary 130 } else { "本阶段仍然保持教学边界，不追求完整 VTK 功能，只保留理解当前主题必需的代码。" }
  $classItems = @($classes | Select-Object -First 12)
  $includeItems = @($includes | Select-Object -First 8)
  $callItems = if ($calls.Count) { $calls } else { @("Update", "SetMapper", "AddActor", "Render") }
  $sourcePathItems = @("Rendering/vtkRenderer", "Rendering/vtkActor", "Rendering/vtkMapper", "Rendering/vtkRenderWindow", "Graphics/vtkPolyData", "Filtering/vtkSource")

  $slides = @"
<section class="slide accent" data-layout="SWISS-COVER-ASCII" data-animate="hero">
  <div class="canvas-card">
    <canvas class="ascii-bg" aria-hidden="true"></canvas>
    <div class="chrome-min"><div class="l">MiniVTK Teaching Deck</div><div class="r">Stage $("{0:00}" -f $num) / 200</div></div>
    <div style="flex:1;padding:0;display:grid;grid-template-rows:auto 1fr auto;gap:2.4vh">
      <div data-anim="kicker" class="t-meta" style="color:rgba(255,255,255,.78);letter-spacing:.22em">VTK 5.10.1 · OpenGL 封装学习</div>
      <h1 data-anim="title" style="align-self:center;font-family:var(--sans),var(--sans-zh);font-weight:200;font-size:min(8.4vw,14.8vh);line-height:.98;letter-spacing:-.025em;color:#fff">Stage $("{0:00}" -f $num)<br/><span style="font-style:italic;font-weight:300">$(HtmlEscape $title)</span></h1>
      <div data-anim="bottom" style="border-top:1px solid rgba(255,255,255,.24);padding-top:2vh">
        <p class="lead" style="max-width:64ch;color:rgba(255,255,255,.86);font-weight:300">$(HtmlEscape $goalLead)</p>
      </div>
    </div>
  </div>
</section>

<section class="slide light" data-layout="S03" data-animate="statement">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Problem · Why This Stage</div><div class="r">$("{0:00}" -f $num) · 02 / 10</div></div>
    <div style="flex:1;padding:0;display:grid;grid-template-columns:5fr 7fr;gap:4vw;align-items:center">
      <div data-anim="left" style="font-size:min(6.2vw,11vh);font-weight:200;line-height:1;letter-spacing:-.03em">本阶段<br/>解决什么</div>
      <div data-anim="right" class="grey-block" style="min-height:48vh;display:flex;flex-direction:column;justify-content:center;gap:2vh">
        <div class="t-meta">Core Question</div>
        <p class="lead">$(HtmlEscape $whyLead)</p>
        <p class="body-sm">学习目标不是复刻完整 VTK，而是把一个概念压缩到可以顺着源码读完的程度。</p>
      </div>
    </div>
  </div>
</section>

<section class="slide light" data-layout="S08" data-animate="duo-mirror">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Delta · Previous vs Current</div><div class="r">$("{0:00}" -f $num) · 03 / 10</div></div>
    <div class="duo-compare" data-anim="up" style="flex:1">
      <div><div class="t-meta">上一阶段</div><h2 class="h-md" style="margin-top:2vh">已有最小骨架</h2><p class="body">$(HtmlEscape $prevNote)</p></div>
      <div class="vrule"></div>
      <div><div class="t-meta" style="color:var(--accent)">当前阶段</div><h2 class="h-md" style="margin-top:2vh">$(HtmlEscape $title)</h2><p class="body">$(HtmlEscape $goalLead)</p></div>
    </div>
  </div>
</section>

<section class="slide light" data-layout="S15" data-animate="matrix-fill">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Classes · MiniVTK Surface</div><div class="r">$("{0:00}" -f $num) · 04 / 10</div></div>
    <div data-anim="line" style="display:flex;flex-direction:column;gap:1.4vh"><div class="t-meta">Header Inventory</div><h2 class="h-xl-zh" style="font-size:min(5.6vw,9.8vh)">类清单不是目录，是阅读地图</h2></div>
    <div class="matrix-fill" data-anim="up" style="margin-top:4vh">
      $(($classItems | ForEach-Object { "<div class=""matrix-cell card-fill""><span>" + (HtmlEscape $_) + "</span></div>" }) -join "`n")
    </div>
    <div data-anim="up" style="margin-top:auto;display:flex;align-items:end;justify-content:space-between;border-top:1px solid var(--border-subtle);padding-top:1.8vh"><div><div class="t-meta">Headers</div><div style="font-size:min(7vw,11vh);font-weight:200;line-height:.9">$($classes.Count)</div></div><p class="body-sm" style="max-width:46ch">这些头文件共同构成本阶段的最小 VTK 风格 API 面。</p></div>
  </div>
</section>

<section class="slide light" data-layout="S11" data-animate="timeline-walk">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Call Chain · From Demo To Render</div><div class="r">$("{0:00}" -f $num) · 05 / 10</div></div>
    <div data-anim="line" style="display:flex;flex-direction:column;gap:1.4vh"><div class="t-meta">Execution Path</div><h2 class="h-xl-zh" style="font-size:min(5.6vw,9.8vh)">核心调用链</h2></div>
    <div class="timeline-h" data-anim="up" style="margin-top:7vh">
      $(($callItems | Select-Object -First 6 | ForEach-Object -Begin { $i=1 } -Process { "<div class=""tl-h-node""><div class=""t-meta"">" + ("{0:00}" -f $i) + "</div><div class=""h-md"" style=""font-size:max(24px,1.8vw)"">" + (HtmlEscape $_) + "</div><p class=""body-sm"">Demo 触发该调用后，控制权继续下沉到 MiniVTK 对象。</p></div>"; $i++ }) -join "`n")
    </div>
  </div>
</section>

<section class="slide light" data-layout="S21" data-animate="tech-spec">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Code · Where To Read</div><div class="r">$("{0:00}" -f $num) · 06 / 10</div></div>
    <div data-anim="line" style="display:flex;flex-direction:column;gap:1.4vh"><div class="t-meta">Key Code</div><h2 class="h-xl-zh" style="font-size:min(5.2vw,9.2vh)">关键代码讲解</h2></div>
    <div data-anim="up" style="flex:1;display:grid;grid-template-columns:5fr 7fr;gap:4vw;align-items:start;margin-top:5vh">
      <div><div class="t-meta">Demo Includes</div><ul class="body" style="margin-top:2vh;padding-left:1.2em">$(ListHtml $includeItems)</ul></div>
      <div><div class="t-meta">Reading Focus</div><ul class="body" style="margin-top:2vh;padding-left:1.2em">$(ListHtml $methodItems)</ul></div>
    </div>
  </div>
</section>

<section class="slide light" data-layout="S16" data-animate="field-notes">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Methods · Design Choices</div><div class="r">$("{0:00}" -f $num) · 07 / 10</div></div>
    <div data-anim="line" style="display:flex;flex-direction:column;gap:1.4vh"><div class="t-meta">Implementation Method</div><h2 class="h-xl-zh" style="font-size:min(5.4vw,9.5vh)">为什么这样设计</h2></div>
    <div class="brief-grid" data-anim="up" style="margin-top:5vh">
      $(($methodItems | Select-Object -First 6 | ForEach-Object -Begin { $i=1 } -Process { "<div class=""brief-card card-fill""><div style=""font-size:max(20px,1.45vw);font-weight:400;line-height:1.25"">" + (HtmlEscape (Compact $_ 42)) + "</div><div class=""t-meta"">METHOD " + ("{0:00}" -f $i) + "</div></div>"; $i++ }) -join "`n")
    </div>
  </div>
</section>

<section class="slide light" data-layout="S19" data-animate="four-cards">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">Demo & Tests · Observable Behavior</div><div class="r">$("{0:00}" -f $num) · 08 / 10</div></div>
    <div data-anim="line"><div style="height:2px;background:var(--accent);width:26vw;margin-bottom:4vh"></div><div style="font-size:min(5.2vw,9vh);font-weight:200;line-height:1">Demo 行为与测试覆盖</div></div>
    <div class="four-cards" data-anim="up" style="margin-top:5vh">
      $(CardHtml (@($testLines) + @($benefitItems)) 4)
    </div>
  </div>
</section>

<section class="slide light" data-layout="S17" data-animate="system-diagram">
  <div class="canvas-card">
    <div class="chrome-min"><div class="l">VTK Source · 5.10.1 Reading Path</div><div class="r">$("{0:00}" -f $num) · 09 / 10</div></div>
    <div data-anim="line" style="display:flex;flex-direction:column;gap:1.4vh"><div class="t-meta">Compare With Real VTK</div><h2 class="h-xl-zh" style="font-size:min(5.2vw,9.2vh)">对照 VTK 5.10.1 的源码路径</h2></div>
    <div data-anim="up" style="flex:1;display:grid;grid-template-columns:5fr 7fr;gap:4vw;align-items:center">
      <div><p class="lead">MiniVTK 的价值在于缩短路径；读完本阶段后，再回到 VTK 5.10.1 看同名或同职责类，会更容易识别哪些是核心职责，哪些是工程扩展。</p></div>
      <div class="system-diagram" style="display:grid;grid-template-columns:1fr 1fr;gap:1.2vw">
        $(($sourcePathItems | Select-Object -First 6 | ForEach-Object { "<div class=""card-fill"" style=""padding:2vh 1.4vw""><div class=""t-meta"">VTK</div><div class=""body-sm"">" + (HtmlEscape $_) + "</div></div>" }) -join "`n")
      </div>
    </div>
  </div>
</section>

<section class="slide dark" data-layout="SWISS-CLOSING-ASCII" data-animate="split-statement">
  <div class="canvas-card closing-split" style="padding:0">
    <div class="half b-accent" style="position:relative;background:var(--accent);color:var(--accent-on)">
      <canvas class="ascii-bg" aria-hidden="true"></canvas>
      <div class="chrome-min"><div class="l">Boundary</div><div class="r">$("{0:00}" -f $num) · 10 / 10</div></div>
      <div data-anim="left" style="font-size:min(6.8vw,12vh);font-weight:200;line-height:.96;letter-spacing:-.03em">边界<br/>与下一步</div>
    </div>
    <div class="half" style="background:var(--ink);color:var(--paper)">
      <div class="chrome-min"><div class="l">Takeaway</div><div class="r">MiniVTK</div></div>
      <div data-anim="right" style="display:flex;flex-direction:column;gap:2.4vh;justify-content:center;height:100%">
        <p class="lead" style="color:rgba(255,255,255,.86)">$(HtmlEscape $boundaryLead)</p>
        <p class="body" style="color:rgba(255,255,255,.72)">下一阶段继续只增加一个核心概念，避免把学习路径重新变成完整 VTK 的复杂度。</p>
      </div>
    </div>
  </div>
</section>
"@

  $deck = $template -replace '\[必填\] 替换为 PPT 标题 · Deck Title', ("Stage {0:00} 教学PPT · {1}" -f $num, $title)
  $deck = [regex]::Replace($deck, '(?s)<div id="deck">.*?</div>\s*<div id="nav">', "<div id=""deck"">`n$slides`n</div>`n`n<div id=""nav"">")
  $outPath = Join-Path $stageDir.FullName "docs\stage-ppt.html"
  Set-Content -Path $outPath -Value $deck -Encoding UTF8
  Write-Host "generated $($stageDir.Name)"
}
