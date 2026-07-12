#include "vtkAppendFilterComplete.h"

#include <iostream>

int main()
{
  vtkAppendFilterComplete stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(266) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}