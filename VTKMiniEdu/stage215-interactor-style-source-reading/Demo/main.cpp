#include "vtkInteractorStyleSourceReading.h"

#include <iostream>

int main()
{
  vtkInteractorStyleSourceReading guide;
  std::cout << "MiniVTK Stage 215 - Interactor Style Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkInteractorStyle") ? 0 : 1;
}