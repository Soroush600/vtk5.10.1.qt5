#include "vtkSceneSaveWithEdits.h"

#include <iostream>

int main()
{
  vtkSceneSaveWithEdits stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(376) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}