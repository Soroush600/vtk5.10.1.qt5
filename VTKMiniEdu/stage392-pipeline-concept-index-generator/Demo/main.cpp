#include "vtkPipelineConceptIndexGenerator.h"

#include <iostream>

int main()
{
  vtkPipelineConceptIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(392) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}