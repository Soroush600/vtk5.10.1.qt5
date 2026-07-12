#include "vtkMultiPassRenderTarget.h"

#include <iostream>

int main()
{
  vtkMultiPassRenderTarget stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(236) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}