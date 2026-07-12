#include "vtkCalculatorFilterLite.h"

#include <iostream>

int main()
{
  vtkCalculatorFilterLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(358) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}