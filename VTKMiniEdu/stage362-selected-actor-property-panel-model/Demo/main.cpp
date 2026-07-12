#include "vtkSelectedActorPropertyPanelModel.h"

#include <iostream>

int main()
{
  vtkSelectedActorPropertyPanelModel stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(362) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}