#include "vtkLookupTableEditor.h"

#include <iostream>

int main()
{
  vtkLookupTableEditor stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(369) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}