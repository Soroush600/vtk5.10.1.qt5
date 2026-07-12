#include "vtkSourceReadingIndexGenerator.h"

#include <iostream>

int main()
{
  vtkSourceReadingIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(390) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}