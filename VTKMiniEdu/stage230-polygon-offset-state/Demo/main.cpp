#include "vtkPolygonOffsetState.h"

#include <iostream>

int main()
{
  vtkPolygonOffsetState stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(230) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}