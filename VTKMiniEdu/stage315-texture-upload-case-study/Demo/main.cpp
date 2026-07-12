#include "vtkTextureUploadCaseStudy.h"

#include <iostream>

int main()
{
  vtkTextureUploadCaseStudy stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(315) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}