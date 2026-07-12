#include "vtkCourseChapterGenerator.h"

#include <iostream>

int main()
{
  vtkCourseChapterGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(396) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}