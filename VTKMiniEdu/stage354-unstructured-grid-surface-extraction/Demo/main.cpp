#include "vtkUnstructuredGridSurfaceExtraction.h"

#include <iostream>

int main()
{
  vtkUnstructuredGridSurfaceExtraction stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(354) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}