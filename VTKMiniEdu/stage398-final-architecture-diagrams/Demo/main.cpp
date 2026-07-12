#include "vtkFinalArchitectureDiagrams.h"

#include <iostream>

int main()
{
  vtkFinalArchitectureDiagrams stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(398) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}