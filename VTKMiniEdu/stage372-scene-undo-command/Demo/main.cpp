#include "vtkSceneUndoCommand.h"

#include <iostream>

int main()
{
  vtkSceneUndoCommand stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(372) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}