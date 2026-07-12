#include "vtkAllStagePptIndex.h"

#include <iostream>

int main()
{
  vtkAllStagePptIndex stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(297) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}