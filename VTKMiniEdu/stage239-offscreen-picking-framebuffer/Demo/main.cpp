#include "vtkOffscreenPickingFramebuffer.h"

#include <iostream>

int main()
{
  vtkOffscreenPickingFramebuffer stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(239) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}