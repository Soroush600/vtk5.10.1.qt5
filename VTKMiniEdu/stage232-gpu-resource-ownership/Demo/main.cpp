#include "vtkGPUResourceOwnership.h"

#include <iostream>

int main()
{
  vtkGPUResourceOwnership stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(232) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}