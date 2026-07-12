#include "vtkTranslateWidget.h"

#include <iostream>

int main()
{
  vtkTranslateWidget stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(364) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}