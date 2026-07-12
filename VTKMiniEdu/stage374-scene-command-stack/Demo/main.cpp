#include "vtkSceneCommandStack.h"

#include <iostream>

int main()
{
  vtkSceneCommandStack stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(374) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}