#include "vtkDebugTraceTextWriter.h"

#include <iostream>

int main()
{
  vtkDebugTraceTextWriter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(332) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}