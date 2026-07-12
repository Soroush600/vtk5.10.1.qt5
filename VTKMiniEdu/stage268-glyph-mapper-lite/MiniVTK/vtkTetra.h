#pragma once

#include "vtkBoundingBox.h"
#include "vtkTypes.h"

#include <cmath>

class vtkTetra
{
public:
  vtkTetra()
  {
    for (int i = 0; i < 4; ++i)
    {
      this->Points[i] = vtkMakeVec3(0.0, 0.0, 0.0);
    }
  }

  int GetCellType() const
  {
    return VTK_TETRA;
  }

  int GetNumberOfPoints() const
  {
    return 4;
  }

  bool SetPoint(int pointId, double x, double y, double z)
  {
    if (pointId < 0 || pointId >= 4)
    {
      return false;
    }
    this->Points[pointId] = vtkMakeVec3(x, y, z);
    return true;
  }

  vtkVec3 GetPoint(int pointId) const
  {
    if (pointId < 0 || pointId >= 4)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Points[pointId];
  }

  vtkBoundingBox GetBounds() const
  {
    vtkBoundingBox bounds;
    for (int i = 0; i < 4; ++i)
    {
      bounds.AddPoint(this->Points[i]);
    }
    return bounds;
  }

  vtkVec3 GetCenter() const
  {
    vtkVec3 sum = vtkMakeVec3(0.0, 0.0, 0.0);
    for (int i = 0; i < 4; ++i)
    {
      sum = vtkAdd(sum, this->Points[i]);
    }
    return vtkScale(sum, 0.25);
  }

  double ComputeVolume() const
  {
    const vtkVec3 a = vtkSubtract(this->Points[1], this->Points[0]);
    const vtkVec3 b = vtkSubtract(this->Points[2], this->Points[0]);
    const vtkVec3 c = vtkSubtract(this->Points[3], this->Points[0]);
    const double tripleProduct = vtkDot(a, vtkCross(b, c));
    return std::fabs(tripleProduct) / 6.0;
  }

private:
  vtkVec3 Points[4];
};
