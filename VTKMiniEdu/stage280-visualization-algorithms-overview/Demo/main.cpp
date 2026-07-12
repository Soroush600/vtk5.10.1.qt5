#include "vtkVisualizationAlgorithmsOverview.h"

#include <iostream>

int main()
{
  vtkVisualizationAlgorithmsOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(280) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}