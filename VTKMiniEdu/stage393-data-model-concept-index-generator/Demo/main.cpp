#include "vtkDataModelConceptIndexGenerator.h"

#include <iostream>

int main()
{
  vtkDataModelConceptIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(393) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}