#include "vtkPipelineUpdateCallStackCaseStudy.h"

#include <iostream>

int main()
{
  vtkPipelineUpdateCallStackCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(304) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}