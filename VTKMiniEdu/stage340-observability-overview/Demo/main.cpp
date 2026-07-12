#include "vtkObservabilityOverview.h"

#include <iostream>

int main()
{
  vtkObservabilityOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(340) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}