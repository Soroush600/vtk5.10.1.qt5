#include "vtkCellDataToPointData.h"

#include <iostream>

int main()
{
  vtkCellDataToPointData stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(246) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}