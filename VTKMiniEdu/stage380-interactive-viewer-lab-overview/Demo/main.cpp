#include "vtkInteractiveViewerLabOverview.h"

#include <iostream>

int main()
{
  vtkInteractiveViewerLabOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(380) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}