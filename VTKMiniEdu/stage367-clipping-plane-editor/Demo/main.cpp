#include "vtkClippingPlaneEditor.h"

#include <iostream>

int main()
{
  vtkClippingPlaneEditor stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(367) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}