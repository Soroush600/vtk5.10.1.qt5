#include "vtkScalarHistogram.h"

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

  vtkScalarHistogram stage;
  failed |= Expect(stage.GetStageNumber() == 345, "stage number should match directory");
  failed |= Expect(stage.IsStage(345), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(346), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("算法实验链") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("生成标量直方图，辅助理解 lookup table 和 threshold。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 345") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("算法实验链") != std::string::npos, "summary should include category");

  return failed;
}