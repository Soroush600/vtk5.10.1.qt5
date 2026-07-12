#include "vtkReferenceCountSourceReading.h"

#include <iostream>

int main()
{
  vtkReferenceCountSourceReading guide;
  std::cout << "MiniVTK Stage 202 - Reference Count Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkObjectBase") ? 0 : 1;
}