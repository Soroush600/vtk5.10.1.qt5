#include "vtkRenderStateBugTeachingCase.h"

#include <iostream>

int main()
{
  vtkRenderStateBugTeachingCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(291) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}