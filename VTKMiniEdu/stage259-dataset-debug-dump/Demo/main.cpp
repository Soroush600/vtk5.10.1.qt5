#include "vtkDatasetDebugDump.h"

#include <iostream>

int main()
{
  vtkDatasetDebugDump stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(259) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}