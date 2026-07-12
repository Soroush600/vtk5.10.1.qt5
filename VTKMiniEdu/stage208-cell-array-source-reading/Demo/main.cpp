#include "vtkCellArraySourceReading.h"

#include <iostream>

int main()
{
  vtkCellArraySourceReading guide;
  std::cout << "MiniVTK Stage 208 - Cell Array Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkCellArray") ? 0 : 1;
}