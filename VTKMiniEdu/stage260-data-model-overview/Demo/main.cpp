#include "vtkDataModelOverview.h"

#include <iostream>

int main()
{
  vtkDataModelOverview stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(260) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}