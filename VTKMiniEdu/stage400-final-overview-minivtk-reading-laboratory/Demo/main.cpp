#include "vtkFinalOverviewMinivtkReadingLaboratory.h"

#include <iostream>

int main()
{
  vtkFinalOverviewMinivtkReadingLaboratory stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(400) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}