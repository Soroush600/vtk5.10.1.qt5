#include "vtkRenderGraphReport.h"

#include <iostream>

int main()
{
  vtkRenderGraphReport stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(338) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}