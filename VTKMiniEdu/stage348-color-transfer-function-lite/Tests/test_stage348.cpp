#include "vtkColorTransferFunctionLite.h"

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

  vtkColorTransferFunctionLite stage;
  failed |= Expect(stage.GetStageNumber() == 348, "stage number should match directory");
  failed |= Expect(stage.IsStage(348), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(349), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("算法实验链") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("加入简化颜色传递函数，支持多个控制点线性插值。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 348") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("算法实验链") != std::string::npos, "summary should include category");

  return failed;
}