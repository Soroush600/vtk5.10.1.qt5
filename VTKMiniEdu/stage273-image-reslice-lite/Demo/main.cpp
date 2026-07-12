#include "vtkImageResliceLite.h"

#include <iostream>

int main()
{
  vtkImageResliceLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(273) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}