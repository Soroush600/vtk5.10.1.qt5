#include "vtkMinivtkArchitectureFinalReview.h"

#include <iostream>

int main()
{
  vtkMinivtkArchitectureFinalReview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(299) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}