#include "vtkAxesActor.h"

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
  vtkAxesActor axes;
  axes.SetTotalLength(2.0, 3.0, 4.0);

  if (axes.GetNumberOfAxes() != 3)
  {
    return Fail("axes actor should expose three axes");
  }

  vtkVec3 xEnd = axes.GetAxisEndPoint(0);
  vtkVec3 yEnd = axes.GetAxisEndPoint(1);
  vtkVec3 zEnd = axes.GetAxisEndPoint(2);

  if (std::fabs(xEnd.x - 2.0) > 1e-9 || xEnd.y != 0.0 || xEnd.z != 0.0)
  {
    return Fail("x axis should end on positive x");
  }
  if (yEnd.x != 0.0 || std::fabs(yEnd.y - 3.0) > 1e-9 || yEnd.z != 0.0)
  {
    return Fail("y axis should end on positive y");
  }
  if (zEnd.x != 0.0 || zEnd.y != 0.0 || std::fabs(zEnd.z - 4.0) > 1e-9)
  {
    return Fail("z axis should end on positive z");
  }

  if (axes.GetAxisLabel(0) != std::string("X") ||
      axes.GetAxisLabel(1) != std::string("Y") ||
      axes.GetAxisLabel(2) != std::string("Z"))
  {
    return Fail("axes actor should keep conventional axis labels");
  }

  return 0;
}
