#include "vtkExecutiveSourceReading.h"

#include <iostream>

int main()
{
  vtkExecutiveSourceReading guide;
  std::cout << "MiniVTK Stage 205 - Executive Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkExecutive") ? 0 : 1;
}