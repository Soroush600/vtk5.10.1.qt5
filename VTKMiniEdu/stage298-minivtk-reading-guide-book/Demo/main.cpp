#include "vtkMinivtkReadingGuideBook.h"

#include <iostream>

int main()
{
  vtkMinivtkReadingGuideBook stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(298) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}