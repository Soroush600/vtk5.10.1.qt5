#include "vtkTextureUnitManager.h"

#include <iostream>

int main()
{
  vtkTextureUnitManager stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(225) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}