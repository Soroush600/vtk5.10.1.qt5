#include "vtkPointIterator.h"

#include <iostream>

int main()
{
  vtkPointIterator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(253) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}