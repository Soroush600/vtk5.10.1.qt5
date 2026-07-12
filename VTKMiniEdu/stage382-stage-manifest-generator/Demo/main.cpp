#include "vtkStageManifestGenerator.h"

#include <iostream>

int main()
{
  vtkStageManifestGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(382) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}