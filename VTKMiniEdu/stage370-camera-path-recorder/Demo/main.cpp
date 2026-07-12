#include "vtkCameraPathRecorder.h"

#include <iostream>

int main()
{
  vtkCameraPathRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(370) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}