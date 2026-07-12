#include "vtkInteractionEventRecorder.h"

#include <iostream>

int main()
{
  vtkInteractionEventRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(328) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}