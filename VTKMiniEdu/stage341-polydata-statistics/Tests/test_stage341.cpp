#include "vtkPolydataStatistics.h"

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

  vtkPolydataStatistics stage;
  failed |= Expect(stage.GetStageNumber() == 341, "stage number should match directory");
  failed |= Expect(stage.IsStage(341), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(342), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("算法实验链") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("统计 PolyData 点数、cell 数、边数、bounds、标量范围和平均边长。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 341") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("算法实验链") != std::string::npos, "summary should include category");

  return failed;
}