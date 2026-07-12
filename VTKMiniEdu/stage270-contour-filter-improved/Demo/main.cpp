#include "vtkContourFilterImproved.h"

#include <iostream>

int main()
{
  vtkContourFilterImproved stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(270) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}