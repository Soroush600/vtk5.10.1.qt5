#include "vtkUnifiedDebugEvent.h"

#include <iostream>

int main()
{
  vtkUnifiedDebugEvent stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(321) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}