#pragma once

#include "vtkTypes.h"

#include <string>

class vtkAxesActor
{
public:
  vtkAxesActor()
    : XLength(1.0),
      YLength(1.0),
      ZLength(1.0)
  {
  }

  void SetTotalLength(double x, double y, double z)
  {
    if (x > 0.0) this->XLength = x;
    if (y > 0.0) this->YLength = y;
    if (z > 0.0) this->ZLength = z;
  }

  int GetNumberOfAxes() const { return 3; }

  vtkVec3 GetAxisStartPoint(int index) const
  {
    (void)index;
    return vtkMakeVec3(0.0, 0.0, 0.0);
  }

  vtkVec3 GetAxisEndPoint(int index) const
  {
    if (index == 0)
    {
      return vtkMakeVec3(this->XLength, 0.0, 0.0);
    }
    if (index == 1)
    {
      return vtkMakeVec3(0.0, this->YLength, 0.0);
    }
    if (index == 2)
    {
      return vtkMakeVec3(0.0, 0.0, this->ZLength);
    }
    return vtkMakeVec3(0.0, 0.0, 0.0);
  }

  std::string GetAxisLabel(int index) const
  {
    if (index == 0) return "X";
    if (index == 1) return "Y";
    if (index == 2) return "Z";
    return "";
  }

private:
  double XLength;
  double YLength;
  double ZLength;
};
