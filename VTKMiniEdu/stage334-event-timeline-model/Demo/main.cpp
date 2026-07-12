#include "vtkEventTimelineModel.h"

#include <iostream>

int main()
{
  vtkEventTimelineModel stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(334) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}