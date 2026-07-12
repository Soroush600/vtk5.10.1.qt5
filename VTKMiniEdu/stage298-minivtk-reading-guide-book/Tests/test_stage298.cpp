#include "vtkMinivtkReadingGuideBook.h"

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

  vtkMinivtkReadingGuideBook stage;
  failed |= Expect(stage.GetStageNumber() == 298, "stage number should match directory");
  failed |= Expect(stage.IsStage(298), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(299), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("教学工具和课程化收束") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("生成 MiniVTK 阅读指南，给出不同学习目标的阅读路线。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 298") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("教学工具和课程化收束") != std::string::npos, "summary should include category");

  return failed;
}