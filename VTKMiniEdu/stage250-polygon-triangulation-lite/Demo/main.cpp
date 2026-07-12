#include "vtkPolygonTriangulationLite.h"

#include <iostream>

int main()
{
  vtkPolygonTriangulationLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(250) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}