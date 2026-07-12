#include "vtkObserverEventPropagationCaseStudy.h"

#include <iostream>

int main()
{
  vtkObserverEventPropagationCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(302) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}