#include "vtkStageDependencyGraph.h"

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

  vtkStageDependencyGraph stage;
  failed |= Expect(stage.GetStageNumber() == 281, "stage number should match directory");
  failed |= Expect(stage.IsStage(281), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(282), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("教学工具和课程化收束") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("生成 stage 依赖图，说明每个阶段从哪些概念演进而来。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfMethods() >= 4, "stage should expose teaching methods");
  failed |= Expect(std::string(stage.GetMethod(0)).find("MiniVTK") != std::string::npos, "first method should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 281") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("教学工具和课程化收束") != std::string::npos, "summary should include category");

  return failed;
}