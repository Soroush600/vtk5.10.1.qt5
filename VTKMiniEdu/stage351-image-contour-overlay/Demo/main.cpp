#include "vtkImageContourOverlay.h"

#include <iostream>

int main()
{
  vtkImageContourOverlay stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(351) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}