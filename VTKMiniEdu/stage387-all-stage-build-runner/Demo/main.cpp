#include "vtkAllStageBuildRunner.h"

#include <iostream>

int main()
{
  vtkAllStageBuildRunner stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(387) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}