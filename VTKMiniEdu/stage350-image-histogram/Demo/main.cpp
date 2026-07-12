#include "vtkImageHistogram.h"

#include <iostream>

int main()
{
  vtkImageHistogram stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(350) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}