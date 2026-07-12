#include "vtkDepthStencilState.h"

#include <iostream>

int main()
{
  vtkDepthStencilState stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(228) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}