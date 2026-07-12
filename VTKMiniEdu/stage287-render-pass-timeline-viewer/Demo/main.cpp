#include "vtkRenderPassTimelineViewer.h"

#include <iostream>

int main()
{
  vtkRenderPassTimelineViewer stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(287) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}