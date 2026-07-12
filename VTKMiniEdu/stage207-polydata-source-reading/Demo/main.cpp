#include "vtkPolyDataSourceReading.h"

#include <iostream>

int main()
{
  vtkPolyDataSourceReading guide;
  std::cout << "MiniVTK Stage 207 - PolyData Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkPolyData") ? 0 : 1;
}