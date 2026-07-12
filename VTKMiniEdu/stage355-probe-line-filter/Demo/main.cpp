#include "vtkProbeLineFilter.h"

#include <iostream>

int main()
{
  vtkProbeLineFilter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(355) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}