#include "vtkSceneObjectTree.h"

#include <iostream>

int main()
{
  vtkSceneObjectTree stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(375) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}