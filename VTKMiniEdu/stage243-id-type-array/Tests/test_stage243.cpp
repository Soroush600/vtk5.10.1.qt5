#include "vtkIDTypeArray.h"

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

  vtkIDTypeArray stage;
  failed |= Expect(stage.GetStageNumber() == 243, "stage number should match directory");
  failed |= Expect(stage.IsStage(243), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(244), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("数据模型深化") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("加入 `vtkIdTypeArray`，解释 id 数组为什么不同于普通 int array。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 243") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("数据模型深化") != std::string::npos, "summary should include category");

  return failed;
}