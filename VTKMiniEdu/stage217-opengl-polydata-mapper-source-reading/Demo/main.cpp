#include "vtkOpenGLPolyDataMapperSourceReading.h"

#include <iostream>

int main()
{
  vtkOpenGLPolyDataMapperSourceReading guide;
  std::cout << "MiniVTK Stage 217 - OpenGL PolyData Mapper Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkOpenGLPolyDataMapper") ? 0 : 1;
}