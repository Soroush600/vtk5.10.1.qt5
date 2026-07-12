#include "vtkFeatureEdgesLite.h"

#include <iostream>

int main()
{
  vtkFeatureEdgesLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(278) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}