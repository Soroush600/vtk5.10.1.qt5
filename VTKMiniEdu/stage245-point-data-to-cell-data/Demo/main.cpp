#include "vtkPointDataToCellData.h"

#include <iostream>

int main()
{
  vtkPointDataToCellData stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(245) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}