#include "vtkObjectSourceReading.h"

#include <iostream>

int main()
{
  vtkObjectSourceReading guide;
  std::cout << "MiniVTK Stage 201 - VTK Object Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkObject") ? 0 : 1;
}