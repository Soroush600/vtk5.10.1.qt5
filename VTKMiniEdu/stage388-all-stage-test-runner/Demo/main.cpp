#include "vtkAllStageTestRunner.h"

#include <iostream>

int main()
{
  vtkAllStageTestRunner stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(388) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}