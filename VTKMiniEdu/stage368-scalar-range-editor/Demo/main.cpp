#include "vtkScalarRangeEditor.h"

#include <iostream>

int main()
{
  vtkScalarRangeEditor stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(368) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}