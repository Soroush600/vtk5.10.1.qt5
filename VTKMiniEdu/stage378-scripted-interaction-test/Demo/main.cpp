#include "vtkScriptedInteractionTest.h"

#include <iostream>

int main()
{
  vtkScriptedInteractionTest stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(378) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}