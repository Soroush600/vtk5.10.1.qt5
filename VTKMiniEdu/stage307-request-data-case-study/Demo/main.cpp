#include "vtkRequestDataCaseStudy.h"

#include <iostream>

int main()
{
  vtkRequestDataCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(307) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}