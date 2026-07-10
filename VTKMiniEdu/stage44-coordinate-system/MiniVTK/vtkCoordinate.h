#pragma once

#include "vtkTypes.h"

enum vtkCoordinateSystem
{
  VTK_WORLD = 0,
  VTK_DISPLAY = 1,
  VTK_NORMALIZED_DISPLAY = 2,
  VTK_VIEWPORT = 3,
  VTK_NORMALIZED_VIEWPORT = 4
};

class vtkCoordinate
{
public:
  vtkCoordinate()
    : CoordinateSystem(VTK_WORLD),
      Value(vtkMakeVec3(0.0, 0.0, 0.0))
  {
  }

  void SetCoordinateSystem(vtkCoordinateSystem system)
  {
    this->CoordinateSystem = system;
  }

  vtkCoordinateSystem GetCoordinateSystem() const
  {
    return this->CoordinateSystem;
  }

  void SetCoordinateSystemToWorld() { this->SetCoordinateSystem(VTK_WORLD); }
  void SetCoordinateSystemToDisplay() { this->SetCoordinateSystem(VTK_DISPLAY); }
  void SetCoordinateSystemToNormalizedDisplay() { this->SetCoordinateSystem(VTK_NORMALIZED_DISPLAY); }
  void SetCoordinateSystemToViewport() { this->SetCoordinateSystem(VTK_VIEWPORT); }
  void SetCoordinateSystemToNormalizedViewport() { this->SetCoordinateSystem(VTK_NORMALIZED_VIEWPORT); }

  void SetValue(double x, double y, double z)
  {
    this->Value = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetValue() const { return this->Value; }

  vtkVec3 GetComputedDisplayValue(int width, int height) const
  {
    if (this->CoordinateSystem == VTK_NORMALIZED_DISPLAY)
    {
      return vtkMakeVec3(
        this->Value.x * static_cast<double>(width),
        this->Value.y * static_cast<double>(height),
        this->Value.z);
    }
    return this->Value;
  }

private:
  vtkCoordinateSystem CoordinateSystem;
  vtkVec3 Value;
};
