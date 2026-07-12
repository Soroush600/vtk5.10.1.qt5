#include "vtkClassResponsibilityIndex.h"

#include <iostream>

int main()
{
  vtkClassResponsibilityIndex stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(283) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}