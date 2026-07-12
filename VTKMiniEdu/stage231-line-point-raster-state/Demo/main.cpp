#include "vtkLinePointRasterState.h"

#include <iostream>

int main()
{
  vtkLinePointRasterState stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(231) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}