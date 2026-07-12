#include "vtkRegionExtractionLite.h"

#include <iostream>

int main()
{
  vtkRegionExtractionLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(344) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}