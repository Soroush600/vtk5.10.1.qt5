#include "vtkColorAttachmentManager.h"

#include <iostream>

int main()
{
  vtkColorAttachmentManager stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(237) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}