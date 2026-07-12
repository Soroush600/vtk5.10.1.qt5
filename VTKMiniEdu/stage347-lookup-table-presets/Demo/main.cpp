#include "vtkLookupTablePresets.h"

#include <iostream>

int main()
{
  vtkLookupTablePresets stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(347) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}