#include "vtkCoordinate.h"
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
}

int main()
{
  vtkCamera camera;
  camera.SetPosition(0.0, -6.0, 0.0);
  camera.SetFocalPoint(0.0, 0.0, 0.0);
  camera.SetViewUp(0.0, 0.0, 1.0);
  camera.SetClippingRange(0.1, 100.0);

  vtkCoordinate center;
  center.SetCoordinateSystemToWorld();
  center.SetValue(0.0, 0.0, 0.0);

  vtkVec3 display = center.GetComputedDisplayValue(&camera, 800, 600);
  if (std::fabs(display.x - 400.0) > 1e-6 ||
      std::fabs(display.y - 300.0) > 1e-6)
  {
    return Fail("world focal point should project to display center");
  }
  if (display.z < 0.0 || display.z > 1.0)
  {
    return Fail("projected depth should be normalized to display depth range");
  }

  vtkCoordinate normalized;
  normalized.SetCoordinateSystemToNormalizedDisplay();
  normalized.SetValue(0.25, 0.75, 0.0);
  display = normalized.GetComputedDisplayValue(&camera, 800, 600);
  if (std::fabs(display.x - 200.0) > 1e-9 ||
      std::fabs(display.y - 450.0) > 1e-9)
  {
    return Fail("normalized display conversion should still work with a camera overload");
  }

  return 0;
}
