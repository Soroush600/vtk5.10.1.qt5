#include "vtkVTKClassMappingTable.h"

#include <iostream>

int main()
{
  vtkVTKClassMappingTable stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(284) && stage.GetNumberOfMethods() >= 4 ? 0 : 1;
}