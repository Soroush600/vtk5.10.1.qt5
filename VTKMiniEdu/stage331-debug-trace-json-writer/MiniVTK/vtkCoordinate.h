#pragma once

#include "vtkCamera.h"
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

  vtkVec3 GetComputedDisplayValue(vtkCamera* camera, int width, int height) const
  {
    if (this->CoordinateSystem != VTK_WORLD || !camera)
    {
      return this->GetComputedDisplayValue(width, height);
    }

    const double aspect = height == 0 ? 1.0 :
      static_cast<double>(width) / static_cast<double>(height);
    const vtkMatrix4x4 composite = camera->GetCompositeProjectionMatrix(aspect);
    const vtkVec3 ndc = composite.MultiplyPoint(this->Value);
    return vtkMakeVec3(
      (ndc.x + 1.0) * 0.5 * static_cast<double>(width),
      (ndc.y + 1.0) * 0.5 * static_cast<double>(height),
      (ndc.z + 1.0) * 0.5);
  }

private:
  vtkCoordinateSystem CoordinateSystem;
  vtkVec3 Value;
};
