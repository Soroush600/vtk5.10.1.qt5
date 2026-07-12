#include "vtkMaskPointsFilter.h"

#include <iostream>

int main()
{
  vtkMaskPointsFilter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(262) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}