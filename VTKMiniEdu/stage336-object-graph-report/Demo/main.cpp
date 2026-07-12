#include "vtkObjectGraphReport.h"

#include <iostream>

int main()
{
  vtkObjectGraphReport stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(336) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}