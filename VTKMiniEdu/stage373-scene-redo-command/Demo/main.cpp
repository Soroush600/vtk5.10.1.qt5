#include "vtkSceneRedoCommand.h"

#include <iostream>

int main()
{
  vtkSceneRedoCommand stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(373) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}