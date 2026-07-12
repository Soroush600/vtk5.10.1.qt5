#include "vtkPipelineInvalidationTeachingCase.h"

#include <iostream>

int main()
{
  vtkPipelineInvalidationTeachingCase stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(290) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}