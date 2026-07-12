#include "vtkLinePointRasterState.h"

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

  vtkLinePointRasterState stage;
  failed |= Expect(stage.GetStageNumber() == 231, "stage number should match directory");
  failed |= Expect(stage.IsStage(231), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(232), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("OpenGL 后端成熟化") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("集中管理 line width、point size 和 point sprite 相关状态。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 231") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("OpenGL 后端成熟化") != std::string::npos, "summary should include category");

  return failed;
}