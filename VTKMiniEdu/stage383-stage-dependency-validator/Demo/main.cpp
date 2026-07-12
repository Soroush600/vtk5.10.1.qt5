#include "vtkStageDependencyValidator.h"

#include <iostream>

int main()
{
  vtkStageDependencyValidator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(383) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}