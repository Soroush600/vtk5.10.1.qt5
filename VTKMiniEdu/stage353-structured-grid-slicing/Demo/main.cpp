#include "vtkStructuredGridSlicing.h"

#include <iostream>

int main()
{
  vtkStructuredGridSlicing stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(353) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}