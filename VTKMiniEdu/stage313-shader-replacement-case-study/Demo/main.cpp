#include "vtkShaderReplacementCaseStudy.h"

#include <iostream>

int main()
{
  vtkShaderReplacementCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(313) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}