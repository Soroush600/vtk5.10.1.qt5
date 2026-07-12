#include "vtkMapperPullDataCaseStudy.h"

#include <iostream>

int main()
{
  vtkMapperPullDataCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(308) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}