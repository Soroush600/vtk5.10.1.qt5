#include "vtkInteractorSourceReading.h"

#include <iostream>

int main()
{
  vtkInteractorSourceReading guide;
  std::cout << "MiniVTK Stage 214 - Interactor Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkRenderWindowInteractor") ? 0 : 1;
}