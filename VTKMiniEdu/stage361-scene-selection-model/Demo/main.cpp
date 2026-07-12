#include "vtkSceneSelectionModel.h"

#include <iostream>

int main()
{
  vtkSceneSelectionModel stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(361) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}