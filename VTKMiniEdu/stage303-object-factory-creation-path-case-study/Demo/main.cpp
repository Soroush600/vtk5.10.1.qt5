#include "vtkObjectFactoryCreationPathCaseStudy.h"

#include <iostream>

int main()
{
  vtkObjectFactoryCreationPathCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(303) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}