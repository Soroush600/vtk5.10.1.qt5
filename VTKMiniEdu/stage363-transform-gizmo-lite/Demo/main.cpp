#include "vtkTransformGizmoLite.h"

#include <iostream>

int main()
{
  vtkTransformGizmoLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(363) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}