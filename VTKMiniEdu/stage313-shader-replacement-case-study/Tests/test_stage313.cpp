#include "vtkShaderReplacementCaseStudy.h"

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

  vtkShaderReplacementCaseStudy stage;
  failed |= Expect(stage.GetStageNumber() == 313, "stage number should match directory");
  failed |= Expect(stage.IsStage(313), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(314), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("真实源码对照案例") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("围绕 shader 模板、替换点和最终源码生成构造案例。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 313") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("真实源码对照案例") != std::string::npos, "summary should include category");

  return failed;
}