#include "vtkDatasetMemoryReport.h"

#include <iostream>

int main()
{
  vtkDatasetMemoryReport stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(258) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}