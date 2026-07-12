#include "vtkCameraPathPlayback.h"

#include <iostream>

int main()
{
  vtkCameraPathPlayback stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(371) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}