#include "vtkRenderWindowSourceReading.h"

#include <iostream>

int main()
{
  vtkRenderWindowSourceReading guide;
  std::cout << "MiniVTK Stage 213 - Render Window Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkRenderWindow") ? 0 : 1;
}