#include "vtkFBOOffscreenRenderCaseStudy.h"

#include <iostream>

int main()
{
  vtkFBOOffscreenRenderCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(316) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}