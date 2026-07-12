#include "vtkDataArraySourceReading.h"

#include <iostream>

int main()
{
  vtkDataArraySourceReading guide;
  std::cout << "MiniVTK Stage 209 - Data Array Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkDataArray") ? 0 : 1;
}