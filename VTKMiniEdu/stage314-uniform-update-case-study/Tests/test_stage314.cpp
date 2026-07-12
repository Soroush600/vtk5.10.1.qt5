#include "vtkUniformUpdateCaseStudy.h"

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

  vtkUniformUpdateCaseStudy stage;
  failed |= Expect(stage.GetStageNumber() == 314, "stage number should match directory");
  failed |= Expect(stage.IsStage(314), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(315), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("真实源码对照案例") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("围绕 camera matrix、property、light 和 texture uniform 更新构造案例。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 314") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("真实源码对照案例") != std::string::npos, "summary should include category");

  return failed;
}