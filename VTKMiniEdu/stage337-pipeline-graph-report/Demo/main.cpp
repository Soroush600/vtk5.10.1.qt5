#include "vtkPipelineGraphReport.h"

#include <iostream>

int main()
{
  vtkPipelineGraphReport stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(337) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}