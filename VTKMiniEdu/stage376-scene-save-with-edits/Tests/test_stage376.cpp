#include "vtkSceneSaveWithEdits.h"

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

  vtkSceneSaveWithEdits stage;
  failed |= Expect(stage.GetStageNumber() == 376, "stage number should match directory");
  failed |= Expect(stage.IsStage(376), "IsStage should accept current number");
  failed |= Expect(!stage.IsStage(377), "IsStage should reject another number");
  failed |= Expect(std::string(stage.GetCategory()).find("交互式场景编辑") != std::string::npos, "category should match roadmap section");
  failed |= Expect(std::string(stage.GetDescription()).find("保存数据文件、相机、属性和编辑操作结果。") != std::string::npos, "description should match roadmap");
  failed |= Expect(stage.GetNumberOfStudyPoints() >= 4, "stage should expose study points");
  failed |= Expect(std::string(stage.GetStudyPoint(0)).find("MiniVTK") != std::string::npos, "first study point should mention MiniVTK");
  failed |= Expect(stage.BuildSummary().find("Stage 376") != std::string::npos, "summary should include stage number");
  failed |= Expect(stage.BuildSummary().find("交互式场景编辑") != std::string::npos, "summary should include category");

  return failed;
}