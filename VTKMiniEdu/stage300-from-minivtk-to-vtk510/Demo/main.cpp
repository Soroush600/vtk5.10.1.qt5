#include "vtkFromMinivtkToVtk510.h"

#include <iostream>

int main()
{
  vtkFromMinivtkToVtk510 stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(300) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}