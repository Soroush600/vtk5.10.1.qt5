#include "vtkStageMetadataSchema.h"

#include <iostream>

int main()
{
  vtkStageMetadataSchema stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(381) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}