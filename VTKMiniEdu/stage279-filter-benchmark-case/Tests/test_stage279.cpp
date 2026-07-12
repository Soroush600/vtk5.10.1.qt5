#include "vtkFilterBenchmarkCase.h"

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

  vtkFilterBenchmarkCase stage;
  failed |= Expect(stage.GetStageNumber() == 279, "stage number should match directory");
  failed |= Expect(stage.IsStage(279), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(280), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("可视化算法小闭环") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("建立 filter 性能和执行次数基准案例。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 279") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("可视化算法小闭环") != std::string::npos, "summary should include category");

  return failed;
}