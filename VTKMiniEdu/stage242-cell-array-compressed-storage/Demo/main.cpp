#include "vtkCellArrayCompressedStorage.h"

#include <iostream>

int main()
{
  vtkCellArrayCompressedStorage stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(242) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}