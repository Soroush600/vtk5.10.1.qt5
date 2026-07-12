#include "vtkGPUResourceRecorder.h"

#include <iostream>

int main()
{
  vtkGPUResourceRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(327) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}