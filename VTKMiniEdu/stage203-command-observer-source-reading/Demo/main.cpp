#include "vtkCommandObserverSourceReading.h"

#include <iostream>

int main()
{
  vtkCommandObserverSourceReading guide;
  std::cout << "MiniVTK Stage 203 - Command Observer Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkCommand") ? 0 : 1;
}