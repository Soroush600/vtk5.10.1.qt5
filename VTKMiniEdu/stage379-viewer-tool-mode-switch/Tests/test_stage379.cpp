#include "vtkViewerToolModeSwitch.h"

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

  vtkViewerToolModeSwitch stage;
  failed |= Expect(stage.GetStageNumber() == 379, "stage number should match directory");
  failed |= Expect(stage.IsStage(379), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(380), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("交互式场景编辑") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("在相机、选择、平移、旋转、缩放、裁剪等工具模式间切换。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 379") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("交互式场景编辑") != std::string::npos, "summary should include category");

  return failed;
}