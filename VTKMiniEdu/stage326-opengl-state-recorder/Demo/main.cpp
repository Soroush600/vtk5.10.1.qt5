#include "vtkOpenGLStateRecorder.h"

#include <iostream>

int main()
{
  vtkOpenGLStateRecorder stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(326) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}