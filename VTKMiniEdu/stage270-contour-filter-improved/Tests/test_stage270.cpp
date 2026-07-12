#include "vtkContourFilterImproved.h"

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

  vtkContourFilterImproved stage;
  failed |= Expect(stage.GetStageNumber() == 270, "stage number should match directory");
  failed |= Expect(stage.IsStage(270), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(271), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("可视化算法小闭环") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("改进 contour filter，支持多等值线和 cell data 边界说明。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 270") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("可视化算法小闭环") != std::string::npos, "summary should include category");

  return failed;
}