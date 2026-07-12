#include "vtkRendererRenderLoopCaseStudy.h"

#include <iostream>

int main()
{
  vtkRendererRenderLoopCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(309) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}