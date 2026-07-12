#include "vtkPointsObject.h"

#include <iostream>

int main()
{
  vtkPointsObject stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(241) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}