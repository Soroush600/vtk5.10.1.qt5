#include "vtkThresholdFilter.h"

#include <iostream>

int main()
{
  vtkThresholdFilter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(261) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}