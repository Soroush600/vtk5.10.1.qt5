#include "vtkRotateWidget.h"

#include <iostream>

int main()
{
  vtkRotateWidget stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(365) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}