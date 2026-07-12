#include "vtkMapperSourceReading.h"

#include <iostream>

int main()
{
  vtkMapperSourceReading guide;
  std::cout << "MiniVTK Stage 210 - Mapper Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkMapper") ? 0 : 1;
}