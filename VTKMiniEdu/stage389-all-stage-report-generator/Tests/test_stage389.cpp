#include "vtkAllStageReportGenerator.h"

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

  vtkAllStageReportGenerator stage;
  failed |= Expect(stage.GetStageNumber() == 389, "stage number should match directory");
  failed |= Expect(stage.IsStage(389), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(390), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("课程化和最终总集") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("生成 all-stage 构建、测试、PPT 和文档报告。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 389") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("课程化和最终总集") != std::string::npos, "summary should include category");

  return failed;
}