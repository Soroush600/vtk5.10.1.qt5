#include "vtkAllStageReportGenerator.h"

#include <iostream>

int main()
{
  vtkAllStageReportGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(389) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}