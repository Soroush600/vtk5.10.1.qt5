#include "vtkVBOVAOBuildCaseStudy.h"

#include <iostream>

int main()
{
  vtkVBOVAOBuildCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(312) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}