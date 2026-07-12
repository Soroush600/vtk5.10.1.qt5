#include "vtkFilterBenchmarkCase.h"

#include <iostream>

int main()
{
  vtkFilterBenchmarkCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(279) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}