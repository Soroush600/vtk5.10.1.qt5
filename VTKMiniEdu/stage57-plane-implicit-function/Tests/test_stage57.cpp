#include "vtkClipPolyData.h"
#include "vtkPlane.h"

#include <cmath>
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
  vtkPlane plane;
  plane.SetOrigin(0.0, 0.0, 2.0);
  plane.SetNormal(0.0, 0.0, 2.0);

  if (std::fabs(plane.EvaluateFunction(vtkMakeVec3(0.0, 0.0, 5.0)) - 3.0) > 1e-9)
  {
    return Fail("plane should evaluate signed distance along normalized normal");
  }
  if (std::fabs(plane.EvaluateFunction(vtkMakeVec3(0.0, 0.0, 0.0)) + 2.0) > 1e-9)
  {
    return Fail("plane should return negative values on the opposite side");
  }

  vtkPolyData input;
  input.AddPoint(0.0, 0.0, 3.0);
  input.AddPoint(1.0, 0.0, 3.0);
  input.AddPoint(0.0, 1.0, 3.0);
  input.AddPoint(0.0, 0.0, 1.0);
  input.AddPoint(1.0, 0.0, 1.0);
  input.AddPoint(0.0, 1.0, 1.0);
  input.AddTriangle(0, 1, 2);
  input.AddTriangle(3, 4, 5);

  vtkClipPolyData clip;
  clip.SetInputData(&input);
  clip.SetClipFunction(&plane);
  clip.Update();

  if (clip.GetOutput()->GetNumberOfTriangles() != 1)
  {
    return Fail("clip polydata should use vtkPlane as its implicit function");
  }

  return 0;
}
