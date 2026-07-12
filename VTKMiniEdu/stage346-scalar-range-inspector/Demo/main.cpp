#include "vtkScalarRangeInspector.h"

#include <iostream>

int main()
{
  vtkScalarRangeInspector stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(346) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}