#include "vtkAlgorithmChainPreset.h"

#include <iostream>

int main()
{
  vtkAlgorithmChainPreset stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(359) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}