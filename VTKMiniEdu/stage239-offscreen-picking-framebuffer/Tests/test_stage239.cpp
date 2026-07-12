#include "vtkOffscreenPickingFramebuffer.h"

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

  vtkOffscreenPickingFramebuffer stage;
  failed |= Expect(stage.GetStageNumber() == 239, "stage number should match directory");
  failed |= Expect(stage.IsStage(239), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(240), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("OpenGL 后端成熟化") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("把硬件拾取用 framebuffer 从普通 offscreen render 中拆出来。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 239") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("OpenGL 后端成熟化") != std::string::npos, "summary should include category");

  return failed;
}