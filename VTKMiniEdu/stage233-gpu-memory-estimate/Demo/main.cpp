#include "vtkGPUMemoryEstimate.h"

#include <iostream>

int main()
{
  vtkGPUMemoryEstimate stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(233) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}