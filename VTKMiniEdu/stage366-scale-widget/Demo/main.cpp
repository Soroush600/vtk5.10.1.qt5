#include "vtkScaleWidget.h"

#include <iostream>

int main()
{
  vtkScaleWidget stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(366) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}