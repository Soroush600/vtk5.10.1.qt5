#include "vtkPolylineRenderingImproved.h"

#include <iostream>

int main()
{
  vtkPolylineRenderingImproved stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(249) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}