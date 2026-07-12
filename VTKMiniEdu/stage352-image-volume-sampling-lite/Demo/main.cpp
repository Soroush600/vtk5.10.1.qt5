#include "vtkImageVolumeSamplingLite.h"

#include <iostream>

int main()
{
  vtkImageVolumeSamplingLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(352) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}