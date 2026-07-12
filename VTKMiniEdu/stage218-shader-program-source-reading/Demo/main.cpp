#include "vtkShaderProgramSourceReading.h"

#include <iostream>

int main()
{
  vtkShaderProgramSourceReading guide;
  std::cout << "MiniVTK Stage 218 - Shader Program Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkShaderProgram") ? 0 : 1;
}