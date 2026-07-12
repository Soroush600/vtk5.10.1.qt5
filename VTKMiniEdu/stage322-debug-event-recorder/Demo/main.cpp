#include "vtkDebugEventRecorder.h"

#include <iostream>

int main()
{
  vtkDebugEventRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(322) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}