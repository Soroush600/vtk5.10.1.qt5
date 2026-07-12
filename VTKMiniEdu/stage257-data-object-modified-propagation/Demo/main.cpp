#include "vtkDataObjectModifiedPropagation.h"

#include <iostream>

int main()
{
  vtkDataObjectModifiedPropagation stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(257) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}