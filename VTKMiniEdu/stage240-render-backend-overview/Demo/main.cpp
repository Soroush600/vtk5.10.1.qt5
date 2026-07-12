#include "vtkRenderBackendOverview.h"

#include <iostream>

int main()
{
  vtkRenderBackendOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(240) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}