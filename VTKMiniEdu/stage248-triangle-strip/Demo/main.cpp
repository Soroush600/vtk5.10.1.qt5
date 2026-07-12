#include "vtkTriangleStrip.h"

#include <iostream>

int main()
{
  vtkTriangleStrip stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(248) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}