#include "vtkPickingBugTeachingCase.h"

#include <iostream>

int main()
{
  vtkPickingBugTeachingCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(292) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}