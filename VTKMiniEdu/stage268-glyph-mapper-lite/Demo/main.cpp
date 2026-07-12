#include "vtkGlyphMapperLite.h"

#include <iostream>

int main()
{
  vtkGlyphMapperLite stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(268) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}