#include "vtkObjectLifetimeRecorder.h"

#include <iostream>

int main()
{
  vtkObjectLifetimeRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(323) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}