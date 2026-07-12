#include "vtkOpenGLCapabilityQuery.h"

#include <iostream>

int main()
{
  vtkOpenGLCapabilityQuery stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(221) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}