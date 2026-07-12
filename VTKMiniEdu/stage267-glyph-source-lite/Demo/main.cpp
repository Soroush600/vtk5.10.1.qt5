#include "vtkGlyphSourceLite.h"

#include <iostream>

int main()
{
  vtkGlyphSourceLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(267) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}