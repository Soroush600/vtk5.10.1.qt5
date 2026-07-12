#include "vtkOpenGLExtensionLoaderLite.h"

#include <iostream>

int main()
{
  vtkOpenGLExtensionLoaderLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(222) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}