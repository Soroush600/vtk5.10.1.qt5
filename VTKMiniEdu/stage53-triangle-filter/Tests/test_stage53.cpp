#include "vtkTriangleFilter.h"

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
  const int p2 = input.AddPoint(1.0, 1.0, 0.0);
  const int p3 = input.AddPoint(0.0, 1.0, 0.0);
  input.AddQuad(p0, p1, p2, p3);

  vtkTriangleFilter filter;
  filter.SetInputData(&input);
  filter.Update();

  vtkPolyData* output = filter.GetOutput();
  if (output->GetNumberOfPoints() != 4)
  {
    return Fail("triangle filter should copy input points");
  }
  if (output->GetNumberOfTriangles() != 2)
  {
    return Fail("triangle filter should split one quad into two triangles");
  }

  const std::array<int, 3>& first = output->GetTriangle(0);
  const std::array<int, 3>& second = output->GetTriangle(1);
  if (first[0] != p0 || first[1] != p1 || first[2] != p2 ||
      second[0] != p0 || second[1] != p2 || second[2] != p3)
  {
    return Fail("triangle filter should split quad along the 0-2 diagonal");
  }

  return 0;
}
