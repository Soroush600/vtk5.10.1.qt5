#include "vtkPolydataStatistics.h"

#include <iostream>

int main()
{
  vtkPolydataStatistics stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(341) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}