#include "vtkExtractEdges.h"

#include <iostream>

int main()
{
  vtkExtractEdges stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(277) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}