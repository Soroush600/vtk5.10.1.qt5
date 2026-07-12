#include "vtkTransformFilter.h"

#include <iostream>

int main()
{
  vtkTransformFilter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(265) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}