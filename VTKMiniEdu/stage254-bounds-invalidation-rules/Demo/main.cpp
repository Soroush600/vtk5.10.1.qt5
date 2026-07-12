#include "vtkBoundsInvalidationRules.h"

#include <iostream>

int main()
{
  vtkBoundsInvalidationRules stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(254) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}