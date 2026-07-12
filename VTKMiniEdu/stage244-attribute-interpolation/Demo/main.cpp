#include "vtkAttributeInterpolation.h"

#include <iostream>

int main()
{
  vtkAttributeInterpolation stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(244) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}