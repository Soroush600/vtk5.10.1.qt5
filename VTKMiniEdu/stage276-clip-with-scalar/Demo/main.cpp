#include "vtkClipWithScalar.h"

#include <iostream>

int main()
{
  vtkClipWithScalar stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(276) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}