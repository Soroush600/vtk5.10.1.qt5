#include "vtkRegressionImageGallery.h"

#include <iostream>

int main()
{
  vtkRegressionImageGallery stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(294) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}