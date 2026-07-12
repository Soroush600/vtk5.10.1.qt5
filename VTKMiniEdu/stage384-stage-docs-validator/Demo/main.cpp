#include "vtkStageDocsValidator.h"

#include <iostream>

int main()
{
  vtkStageDocsValidator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(384) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}