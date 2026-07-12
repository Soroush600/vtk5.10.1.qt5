#include "vtkPipelineRequestTimelineViewer.h"

#include <iostream>

int main()
{
  vtkPipelineRequestTimelineViewer stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(286) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}