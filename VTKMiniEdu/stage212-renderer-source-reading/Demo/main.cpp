#include "vtkRendererSourceReading.h"

#include <iostream>

int main()
{
  vtkRendererSourceReading guide;
  std::cout << "MiniVTK Stage 212 - Renderer Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkRenderer") ? 0 : 1;
}