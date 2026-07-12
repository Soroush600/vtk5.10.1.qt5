#include "vtkPipelineRequestRecorder.h"

#include <iostream>

int main()
{
  vtkPipelineRequestRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(324) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}