#include "vtkInteractorEventLoopCaseStudy.h"

#include <iostream>

int main()
{
  vtkInteractorEventLoopCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(318) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}