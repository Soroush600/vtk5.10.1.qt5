#pragma once

#include "vtkTypes.h"

#include <array>

class vtkSelectionFrustum
{
public:
  vtkSelectionFrustum()
    : Valid(false)
  {
    for (int i = 0; i < 8; ++i)
    {
      this->Corners[static_cast<size_t>(i)] = vtkMakeVec3(0.0, 0.0, 0.0);
    }
  }

  bool BuildFromNormalizedRectangle(double xmin, double ymin, double xmax, double ymax, double nearDepth, double farDepth)
  {
    this->Valid = false;
    if (xmax < xmin || ymax < ymin || nearDepth <= 0.0 || farDepth <= nearDepth)
    {
      return false;
    }

    this->Corners[0] = vtkMakeVec3(xmin * nearDepth, ymin * nearDepth, -nearDepth);
    this->Corners[1] = vtkMakeVec3(xmax * nearDepth, ymin * nearDepth, -nearDepth);
    this->Corners[2] = vtkMakeVec3(xmin * nearDepth, ymax * nearDepth, -nearDepth);
    this->Corners[3] = vtkMakeVec3(xmax * nearDepth, ymax * nearDepth, -nearDepth);
    this->Corners[4] = vtkMakeVec3(xmin * farDepth, ymin * farDepth, -farDepth);
    this->Corners[5] = vtkMakeVec3(xmax * farDepth, ymin * farDepth, -farDepth);
    this->Corners[6] = vtkMakeVec3(xmin * farDepth, ymax * farDepth, -farDepth);
    this->Corners[7] = vtkMakeVec3(xmax * farDepth, ymax * farDepth, -farDepth);

    this->Valid = true;
    return true;
  }

  bool IsValid() const
  {
    return this->Valid;
  }

  int GetNumberOfCorners() const
  {
    return this->Valid ? 8 : 0;
  }

  vtkVec3 GetCorner(int index) const
  {
    if (index < 0 || index >= 8)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Corners[static_cast<size_t>(index)];
  }

private:
  bool Valid;
  std::array<vtkVec3, 8> Corners;
};
