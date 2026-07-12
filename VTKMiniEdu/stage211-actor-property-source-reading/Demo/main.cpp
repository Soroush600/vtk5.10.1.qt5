#include "vtkActorPropertySourceReading.h"

#include <iostream>

int main()
{
  vtkActorPropertySourceReading guide;
  std::cout << "MiniVTK Stage 211 - Actor Property Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkActor") ? 0 : 1;
}