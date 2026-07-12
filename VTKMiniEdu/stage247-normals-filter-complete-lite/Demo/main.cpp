#include "vtkNormalsFilterCompleteLite.h"

#include <iostream>

int main()
{
  vtkNormalsFilterCompleteLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(247) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}