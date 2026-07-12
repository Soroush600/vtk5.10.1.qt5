#include "vtkMarchingSquares.h"

#include <iostream>

int main()
{
  vtkMarchingSquares stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(271) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}