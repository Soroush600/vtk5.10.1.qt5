#include "vtkStreamTracerLite.h"

#include <iostream>

int main()
{
  vtkStreamTracerLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(356) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}