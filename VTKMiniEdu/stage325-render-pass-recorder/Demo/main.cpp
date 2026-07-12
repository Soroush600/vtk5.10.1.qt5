#include "vtkRenderPassRecorder.h"

#include <iostream>

int main()
{
  vtkRenderPassRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(325) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}