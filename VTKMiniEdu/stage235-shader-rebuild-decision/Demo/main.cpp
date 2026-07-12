#include "vtkShaderRebuildDecision.h"

#include <iostream>

int main()
{
  vtkShaderRebuildDecision stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(235) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}