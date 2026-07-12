#include "vtkVisualizationAlgorithmLabOverview.h"

#include <iostream>

int main()
{
  vtkVisualizationAlgorithmLabOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(360) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}