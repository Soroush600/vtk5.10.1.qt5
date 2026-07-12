#include "vtkOpenGLWrapperIndexGenerator.h"

#include <iostream>

int main()
{
  vtkOpenGLWrapperIndexGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(391) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}