#include "vtkCellIterator.h"

#include <iostream>

int main()
{
  vtkCellIterator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(252) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}