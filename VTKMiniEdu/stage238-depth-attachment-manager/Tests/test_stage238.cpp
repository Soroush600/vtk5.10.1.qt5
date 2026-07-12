#include "vtkDepthAttachmentManager.h"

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

  vtkDepthAttachmentManager stage;
  failed |= Expect(stage.GetStageNumber() == 238, "stage number should match directory");
  failed |= Expect(stage.IsStage(238), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(239), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("OpenGL 后端成熟化") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("管理 depth renderbuffer / depth texture 的选择和生命周期。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 238") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("OpenGL 后端成熟化") != std::string::npos, "summary should include category");

  return failed;
}