#include "vtkMeshQualityLite.h"

#include <iostream>

int main()
{
  vtkMeshQualityLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(342) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}