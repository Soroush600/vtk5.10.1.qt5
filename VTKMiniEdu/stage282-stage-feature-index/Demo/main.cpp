#include "vtkStageFeatureIndex.h"

#include <iostream>

int main()
{
  vtkStageFeatureIndex stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(282) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}