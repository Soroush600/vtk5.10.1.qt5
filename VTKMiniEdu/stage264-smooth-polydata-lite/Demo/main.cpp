#include "vtkSmoothPolydataLite.h"

#include <iostream>

int main()
{
  vtkSmoothPolydataLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(264) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}