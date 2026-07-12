#include "vtkObjectLifetimeTimelineViewer.h"

#include <iostream>

int main()
{
  vtkObjectLifetimeTimelineViewer stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(288) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}