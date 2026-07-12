#include "vtkProbeFilterLite.h"

#include <iostream>

int main()
{
  vtkProbeFilterLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(275) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}