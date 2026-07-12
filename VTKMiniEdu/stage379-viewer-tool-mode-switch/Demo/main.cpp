#include "vtkViewerToolModeSwitch.h"

#include <iostream>

int main()
{
  vtkViewerToolModeSwitch stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(379) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}