#include "vtkStageDependencyGraph.h"

#include <iostream>

int main()
{
  vtkStageDependencyGraph stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(281) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}