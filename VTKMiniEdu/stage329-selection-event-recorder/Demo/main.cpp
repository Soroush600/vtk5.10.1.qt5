#include "vtkSelectionEventRecorder.h"

#include <iostream>

int main()
{
  vtkSelectionEventRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(329) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}