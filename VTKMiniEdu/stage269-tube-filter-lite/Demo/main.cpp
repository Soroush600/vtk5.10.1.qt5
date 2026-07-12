#include "vtkTubeFilterLite.h"

#include <iostream>

int main()
{
  vtkTubeFilterLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(269) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}