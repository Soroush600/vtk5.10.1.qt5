#include "vtkRendererSourceReading.h"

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

  vtkRendererSourceReading guide;
  failed |= Expect(std::string(guide.GetTopic()).find("vtkRenderer 源码阅读") != std::string::npos, "topic should describe this source reading stage");
  failed |= Expect(std::string(guide.GetVTKClass()) == "vtkRenderer", "VTK class should match roadmap");
  failed |= Expect(std::string(guide.GetSourcePath()).find("Rendering/vtkRenderer.cxx") != std::string::npos, "source path should match roadmap");
  failed |= Expect(std::string(guide.GetGoal()).find("理解") != std::string::npos || std::string(guide.GetGoal()).find("形成") != std::string::npos, "goal should be Chinese teaching text");
  failed |= Expect(guide.GetNumberOfSteps() >= 4, "guide should expose at least four reading steps");
  failed |= Expect(std::string(guide.GetStep(0)).find("MiniVTK") != std::string::npos, "first step should start from MiniVTK");
  failed |= Expect(guide.MentionsClass("vtkRenderer"), "summary should mention target VTK class");
  failed |= Expect(guide.BuildSummary().find("Source path") != std::string::npos, "summary should include source path");
  failed |= Expect(guide.BuildSummary().find("对照阅读 vtkRenderer 的 view prop 遍历、相机、灯光和 render 入口。") != std::string::npos, "summary should include reading focus");

  return failed;
}