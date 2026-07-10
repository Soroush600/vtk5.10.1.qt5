#include "vtkCleanPolyData.h"

#include <array>
#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkPolyData input;
  const int p0 = input.AddPoint(0.0, 0.0, 0.0);
  const int p1 = input.AddPoint(1.0, 0.0, 0.0);
  const int p2 = input.AddPoint(0.0, 1.0, 0.0);
  const int p3 = input.AddPoint(1.0, 0.0, 0.0);
  input.AddTriangle(p0, p1, p2);
  input.AddTriangle(p0, p3, p2);

  vtkCleanPolyData clean;
  clean.SetInputData(&input);
  clean.Update();

  vtkPolyData* output = clean.GetOutput();
  if (output->GetNumberOfPoints() != 3)
  {
    return Fail("clean polydata should merge duplicate points");
  }
  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("clean polydata should preserve triangle count");
  }

  const std::array<int, 3>& first = output->GetTriangle(0);
  const std::array<int, 3>& second = output->GetTriangle(1);
  if (first[1] != second[1])
  {
    return Fail("clean polydata should remap duplicate point ids to the same output id");
  }

  return 0;
}
