#include "vtkOpenGLStateCacheCaseStudy.h"

#include <iostream>

int main()
{
  vtkOpenGLStateCacheCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(311) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}