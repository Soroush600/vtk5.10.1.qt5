#include "vtkShaderAttributeBinding.h"

#include <iostream>

int main()
{
  vtkShaderAttributeBinding stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(223) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}