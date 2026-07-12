#include "vtkDebugDashboardDataModel.h"

#include <iostream>

int main()
{
  vtkDebugDashboardDataModel stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(339) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}