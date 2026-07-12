#include "vtkAlgorithmConceptIndexGenerator.h"

#include <iostream>

int main()
{
  vtkAlgorithmConceptIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(395) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}