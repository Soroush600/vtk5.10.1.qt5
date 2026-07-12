#include "vtkOpenGLCallMappingTable.h"

#include <iostream>

int main()
{
  vtkOpenGLCallMappingTable stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(285) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}