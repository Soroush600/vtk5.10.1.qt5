#include "vtkRenderWindowContextCaseStudy.h"

#include <iostream>

int main()
{
  vtkRenderWindowContextCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(310) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}