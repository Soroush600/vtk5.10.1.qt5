#include "vtkInteractionConceptIndexGenerator.h"

#include <iostream>

int main()
{
  vtkInteractionConceptIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(394) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}