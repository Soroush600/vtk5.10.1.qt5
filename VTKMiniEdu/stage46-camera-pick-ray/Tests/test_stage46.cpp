#include "vtkCamera.h"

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

bool Nearly(double a, double b)
{
  return std::fabs(a - b) < 1e-6;
}
}

int main()
{
  vtkCamera camera;
  camera.SetPosition(0.0, -6.0, 0.0);
  camera.SetFocalPoint(0.0, 0.0, 0.0);
  camera.SetViewUp(0.0, 0.0, 1.0);

  vtkVec3 origin;
  vtkVec3 direction;
  camera.ComputePickRay(400, 300, 800, 600, origin, direction);

  if (!Nearly(origin.x, 0.0) || !Nearly(origin.y, -6.0) || !Nearly(origin.z, 0.0))
  {
    return Fail("pick ray should start from camera position in perspective mode");
  }
  if (!Nearly(direction.x, 0.0) || !Nearly(direction.y, 1.0) || !Nearly(direction.z, 0.0))
  {
    return Fail("center pick ray should point from camera position to focal point");
  }

  camera.SetParallelProjection(true);
  camera.SetParallelScale(2.0);
  camera.ComputePickRay(800, 600, 800, 600, origin, direction);

  if (!Nearly(direction.x, 0.0) || !Nearly(direction.y, 1.0) || !Nearly(direction.z, 0.0))
  {
    return Fail("parallel pick ray should use camera view direction");
  }
  if (origin.x <= 0.0 || origin.z <= 0.0)
  {
    return Fail("parallel pick ray origin should move across the near image plane");
  }

  return 0;
}
