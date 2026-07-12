#include "vtkAlgorithmPortSourceReading.h"

#include <iostream>

int main()
{
  vtkAlgorithmPortSourceReading guide;
  std::cout << "MiniVTK Stage 206 - Algorithm Port Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkAlgorithm") ? 0 : 1;
}