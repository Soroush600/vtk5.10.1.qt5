#include "vtkClipPolyData.h"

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
  input.AddPoint(0.0, 0.0, 1.0);
  input.AddPoint(1.0, 0.0, 1.0);
  input.AddPoint(0.0, 1.0, 1.0);
  input.AddPoint(0.0, 0.0, -1.0);
  input.AddPoint(1.0, 0.0, -1.0);
  input.AddPoint(0.0, 1.0, -1.0);
  input.AddTriangle(0, 1, 2);
  input.AddTriangle(3, 4, 5);

  vtkClipPolyData clip;
  clip.SetInputData(&input);
  clip.SetPlane(0.0, 0.0, 0.0, 0.0, 0.0, 1.0);
  clip.Update();

  vtkPolyData* output = clip.GetOutput();
  if (output->GetNumberOfPoints() != 6)
  {
    return Fail("clip polydata should copy input points in the lite version");
  }
  if (output->GetNumberOfTriangles() != 1)
  {
    return Fail("clip polydata should keep only triangles on the positive side");
  }
  const std::array<int, 3>& triangle = output->GetTriangle(0);
  if (triangle[0] != 0 || triangle[1] != 1 || triangle[2] != 2)
  {
    return Fail("clip polydata should preserve the kept triangle ids");
  }

  return 0;
}
