#include "vtkShallowCopyObjectGraph.h"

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

  vtkShallowCopyObjectGraph stage;
  failed |= Expect(stage.GetStageNumber() == 255, "stage number should match directory");
  failed |= Expect(stage.IsStage(255), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(256), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("数据模型深化") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("用对象图说明 shallow copy 的共享边界。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 255") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("数据模型深化") != std::string::npos, "summary should include category");

  return failed;
}