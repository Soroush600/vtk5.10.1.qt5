#include "vtkCourseExerciseGenerator.h"

#include <iostream>

int main()
{
  vtkCourseExerciseGenerator stage;
  std::cout << stage.BuildSummary() << std::endl;
  return stage.IsStage(397) && stage.GetNumberOfStudyPoints() >= 4 ? 0 : 1;
}