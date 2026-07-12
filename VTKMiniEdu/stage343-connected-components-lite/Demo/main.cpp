#include "vtkConnectedComponentsLite.h"

#include <iostream>

int main()
{
  vtkConnectedComponentsLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(343) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}