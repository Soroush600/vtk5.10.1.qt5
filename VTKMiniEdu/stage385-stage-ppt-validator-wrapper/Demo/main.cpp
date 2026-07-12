#include "vtkStagePptValidatorWrapper.h"

#include <iostream>

int main()
{
  vtkStagePptValidatorWrapper stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(385) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}