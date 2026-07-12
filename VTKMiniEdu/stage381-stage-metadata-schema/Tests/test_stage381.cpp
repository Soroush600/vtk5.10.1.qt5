#include "vtkStageMetadataSchema.h"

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

  vtkStageMetadataSchema stage;
  failed |= Expect(stage.GetStageNumber() == 381, "stage number should match directory");
  failed |= Expect(stage.IsStage(381), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(382), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("课程化和最终总集") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("定义 stage metadata schema，描述编号、标题、专题、依赖、产物和验证命令。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 381") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("课程化和最终总集") != std::string::npos, "summary should include category");

  return failed;
}