#include "vtkRenderStateStack.h"

#include <iostream>

int main()
{
  vtkRenderStateStack stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(227) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}