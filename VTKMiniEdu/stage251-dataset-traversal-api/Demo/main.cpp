#include "vtkDatasetTraversalAPI.h"

#include <iostream>

int main()
{
  vtkDatasetTraversalAPI stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(251) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}