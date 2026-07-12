#include "vtkSceneLoadWithEdits.h"

#include <iostream>

int main()
{
  vtkSceneLoadWithEdits stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(377) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}