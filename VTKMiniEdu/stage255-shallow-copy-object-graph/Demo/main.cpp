#include "vtkShallowCopyObjectGraph.h"

#include <iostream>

int main()
{
  vtkShallowCopyObjectGraph stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(255) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}