#include "vtkMemoryLeakTeachingCase.h"

#include <iostream>

int main()
{
  vtkMemoryLeakTeachingCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(289) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}