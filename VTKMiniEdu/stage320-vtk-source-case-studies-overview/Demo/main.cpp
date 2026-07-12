#include "vtkVTKSourceCaseStudiesOverview.h"

#include <iostream>

int main()
{
  vtkVTKSourceCaseStudiesOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(320) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}