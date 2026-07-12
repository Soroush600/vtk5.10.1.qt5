#include "vtkStagePptValidatorWrapper.h"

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

  vtkStagePptValidatorWrapper stage;
  failed |= Expect(stage.GetStageNumber() == 385, "stage number should match directory");
  failed |= Expect(stage.IsStage(385), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(386), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("课程化和最终总集") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("封装 PPT 校验器，批量检查所有 stage 的中文 PPT。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 385") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("课程化和最终总集") != std::string::npos, "summary should include category");

  return failed;
}