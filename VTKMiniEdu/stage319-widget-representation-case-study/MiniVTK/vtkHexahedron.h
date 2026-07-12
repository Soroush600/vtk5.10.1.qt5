#pragma once

#include "vtkBoundingBox.h"
#include "vtkTypes.h"

class vtkHexahedron
{
public:
  vtkHexahedron()
  {
    for (int i = 0; i < 8; ++i)
    {
      this->Points[i] = vtkMakeVec3(0.0, 0.0, 0.0);
    }
  }

  int GetCellType() const
  {
    return VTK_HEXAHEDRON;
  }

  int GetNumberOfPoints() const
  {
    return 8;
  }

  bool SetPoint(int pointId, double x, double y, double z)
  {
    if (pointId < 0 || pointId >= 8)
    {
      return false;
    }
    this->Points[pointId] = vtkMakeVec3(x, y, z);
    return true;
  }

  vtkVec3 GetPoint(int pointId) const
  {
    if (pointId < 0 || pointId >= 8)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Points[pointId];
  }

  vtkBoundingBox GetBounds() const
  {
    vtkBoundingBox bounds;
    for (int i = 0; i < 8; ++i)
    {
      bounds.AddPoint(this->Points[i]);
    }
    return bounds;
  }

  vtkVec3 GetCenter() const
  {
    vtkVec3 sum = vtkMakeVec3(0.0, 0.0, 0.0);
    for (int i = 0; i < 8; ++i)
    {
      sum = vtkAdd(sum, this->Points[i]);
    }
    return vtkScale(sum, 0.125);
  }

  double ComputeAxisAlignedVolume() const
  {
    const vtkBoundingBox bounds = this->GetBounds();
    if (!bounds.IsValid())
    {
      return 0.0;
    }
    const vtkVec3 minPoint = bounds.GetMin();
    const vtkVec3 maxPoint = bounds.GetMax();
    return (maxPoint.x - minPoint.x) *
      (maxPoint.y - minPoint.y) *
      (maxPoint.z - minPoint.z);
  }

private:
  vtkVec3 Points[8];
};
