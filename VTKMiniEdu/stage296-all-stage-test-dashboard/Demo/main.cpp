#include "vtkAllStageTestDashboard.h"

#include <iostream>

int main()
{
  vtkAllStageTestDashboard stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(296) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}