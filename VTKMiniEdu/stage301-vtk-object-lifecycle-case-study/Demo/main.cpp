#include "vtkVTKObjectLifecycleCaseStudy.h"

#include <iostream>

int main()
{
  vtkVTKObjectLifecycleCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(301) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}