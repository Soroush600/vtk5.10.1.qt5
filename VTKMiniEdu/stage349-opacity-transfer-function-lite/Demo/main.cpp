#include "vtkOpacityTransferFunctionLite.h"

#include <iostream>

int main()
{
  vtkOpacityTransferFunctionLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(349) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}