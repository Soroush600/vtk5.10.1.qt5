#include "vtkCoordinate.h"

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
  vtkCoordinate coordinate;
  coordinate.SetCoordinateSystemToDisplay();
  coordinate.SetValue(320.0, 120.0, 0.5);

  if (coordinate.GetCoordinateSystem() != VTK_DISPLAY)
  {
    return Fail("coordinate should store the selected coordinate system");
  }

  vtkVec3 value = coordinate.GetValue();
  if (value.x != 320.0 || value.y != 120.0 || value.z != 0.5)
  {
    return Fail("coordinate should store a three component value");
  }

  coordinate.SetCoordinateSystemToNormalizedDisplay();
  coordinate.SetValue(0.25, 0.75, 0.0);
  vtkVec3 display = coordinate.GetComputedDisplayValue(800, 600);
  if (std::fabs(display.x - 200.0) > 1e-9 ||
      std::fabs(display.y - 450.0) > 1e-9 ||
      std::fabs(display.z - 0.0) > 1e-9)
  {
    return Fail("normalized display coordinate should convert to display pixels");
  }

  coordinate.SetCoordinateSystemToWorld();
  if (coordinate.GetComputedDisplayValue(800, 600).x != 0.25)
  {
    return Fail("world coordinate should not be converted by the coordinate object alone");
  }

  return 0;
}
