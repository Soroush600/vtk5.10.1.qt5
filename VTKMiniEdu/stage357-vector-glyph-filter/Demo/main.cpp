#include "vtkVectorGlyphFilter.h"

#include <iostream>

int main()
{
  vtkVectorGlyphFilter stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(357) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}