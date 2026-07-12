#include "vtkShaderBugTeachingCase.h"

#include <iostream>

int main()
{
  vtkShaderBugTeachingCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(293) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}