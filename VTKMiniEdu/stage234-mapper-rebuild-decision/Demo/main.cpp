#include "vtkMapperRebuildDecision.h"

#include <iostream>

int main()
{
  vtkMapperRebuildDecision stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(234) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}