#include "vtkScalarHistogram.h"

#include <iostream>

int main()
{
  vtkScalarHistogram stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(345) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}