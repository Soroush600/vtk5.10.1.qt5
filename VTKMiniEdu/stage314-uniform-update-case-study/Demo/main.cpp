#include "vtkUniformUpdateCaseStudy.h"

#include <iostream>

int main()
{
  vtkUniformUpdateCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(314) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}