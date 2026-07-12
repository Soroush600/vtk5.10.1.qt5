#include "vtkUniformBlockLite.h"

#include <iostream>

int main()
{
  vtkUniformBlockLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(224) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}