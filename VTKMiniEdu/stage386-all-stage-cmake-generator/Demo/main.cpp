#include "vtkAllStageCmakeGenerator.h"

#include <iostream>

int main()
{
  vtkAllStageCmakeGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(386) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}