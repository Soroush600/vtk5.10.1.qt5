#include "vtkWidgetRepresentationCaseStudy.h"

#include <iostream>

int main()
{
  vtkWidgetRepresentationCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(319) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}