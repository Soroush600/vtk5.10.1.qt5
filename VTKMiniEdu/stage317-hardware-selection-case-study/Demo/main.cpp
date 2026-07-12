#include "vtkHardwareSelectionCaseStudy.h"

#include <iostream>

int main()
{
  vtkHardwareSelectionCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(317) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}