#include "vtkSourceReadingOverview.h"

#include <iostream>

int main()
{
  vtkSourceReadingOverview guide;
  std::cout << "MiniVTK Stage 220 - Source Reading Overview" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkSourceMap") ? 0 : 1;
}