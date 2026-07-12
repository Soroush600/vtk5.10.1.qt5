#include "vtkMinivtk400PageStudyGuide.h"

#include <iostream>

int main()
{
  vtkMinivtk400PageStudyGuide stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(399) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}