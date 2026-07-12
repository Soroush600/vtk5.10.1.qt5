#include "vtkDecimatePolydataLite.h"

#include <iostream>

int main()
{
  vtkDecimatePolydataLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(263) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}