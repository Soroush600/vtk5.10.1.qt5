#include "vtkDebugTraceJSONWriter.h"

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

  vtkDebugTraceJSONWriter stage;
  failed |= Expect(stage.GetStageNumber() == 331, "stage number should match directory");
  failed |= Expect(stage.IsStage(331), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(332), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("调试和可观测性系统") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("把 debug trace 输出为 JSON，供外部工具读取。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 331") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("调试和可观测性系统") != std::string::npos, "summary should include category");

  return failed;
}