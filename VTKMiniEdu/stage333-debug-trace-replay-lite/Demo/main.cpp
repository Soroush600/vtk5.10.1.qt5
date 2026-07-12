#include "vtkDebugTraceReplayLite.h"

#include <iostream>

int main()
{
  vtkDebugTraceReplayLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(333) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}