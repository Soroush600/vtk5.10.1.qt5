#include "vtkColorTransferFunctionLite.h"

#include <iostream>

int main()
{
  vtkColorTransferFunctionLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(348) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}