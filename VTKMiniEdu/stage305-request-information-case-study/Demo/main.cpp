#include "vtkRequestInformationCaseStudy.h"

#include <iostream>

int main()
{
  vtkRequestInformationCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(305) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}