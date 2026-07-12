#include "vtkDebugTraceJSONWriter.h"

#include <iostream>

int main()
{
  vtkDebugTraceJSONWriter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(331) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}