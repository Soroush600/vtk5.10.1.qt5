#include "vtkSamplerState.h"

#include <iostream>

int main()
{
  vtkSamplerState stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(226) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}