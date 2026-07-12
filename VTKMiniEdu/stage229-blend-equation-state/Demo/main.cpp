#include "vtkBlendEquationState.h"

#include <iostream>

int main()
{
  vtkBlendEquationState stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(229) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}