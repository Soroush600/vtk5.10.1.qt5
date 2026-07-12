#include "vtkDepthAttachmentManager.h"

#include <iostream>

int main()
{
  vtkDepthAttachmentManager stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(238) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}