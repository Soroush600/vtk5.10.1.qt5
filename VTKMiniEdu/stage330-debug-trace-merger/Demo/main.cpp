#include "vtkDebugTraceMerger.h"

#include <iostream>

int main()
{
  vtkDebugTraceMerger stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(330) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}