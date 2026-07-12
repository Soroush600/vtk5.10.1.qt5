#include "vtkTimelineHTMLReport.h"

#include <iostream>

int main()
{
  vtkTimelineHTMLReport stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(335) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}