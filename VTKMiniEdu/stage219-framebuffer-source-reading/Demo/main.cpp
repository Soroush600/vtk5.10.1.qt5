#include "vtkFramebufferSourceReading.h"

#include <iostream>

int main()
{
  vtkFramebufferSourceReading guide;
  std::cout << "MiniVTK Stage 219 - Framebuffer Source Reading" << std::endl;
  std::cout << guide.BuildSummary() << std::endl;
  return guide.GetNumberOfSteps() >= 4 && guide.MentionsClass("vtkOpenGLFramebufferObject") ? 0 : 1;
}