#include "vtkInformationSourceReading.h"

#include <iostream>

int main()
{
  vtkInformationSourceReading guide;
  std::cout << "MiniVTK Stage 204 - Information Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkInformation") ? 0 : 1;
}