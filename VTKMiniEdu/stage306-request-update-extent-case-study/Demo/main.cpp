#include "vtkRequestUpdateExtentCaseStudy.h"

#include <iostream>

int main()
{
  vtkRequestUpdateExtentCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(306) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}