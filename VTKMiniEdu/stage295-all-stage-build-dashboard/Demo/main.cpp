#include "vtkAllStageBuildDashboard.h"

#include <iostream>

int main()
{
  vtkAllStageBuildDashboard stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(295) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}