#include "vtkObservabilityOverview.h"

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

  vtkObservabilityOverview stage;
  failed |= Expect(stage.GetStageNumber() == 340, "stage number should match directory");
  failed |= Expect(stage.IsStage(340), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(341), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("调试和可观测性系统") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("总结 MiniVTK 可观测性系统，说明它如何辅助阅读 VTK 源码。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 340") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("调试和可观测性系统") != std::string::npos, "summary should include category");

  return failed;
}