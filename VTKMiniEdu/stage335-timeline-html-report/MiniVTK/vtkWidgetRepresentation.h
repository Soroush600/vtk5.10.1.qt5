#pragma once

#include "vtkBoundingBox.h"
#include "vtkTypes.h"

class vtkWidgetRepresentation
{
public:
  vtkWidgetRepresentation()
    : Visibility(true)
    , Translation(vtkMakeVec3(0.0, 0.0, 0.0))
  {
  }

  void SetVisibility(bool value)
  {
    this->Visibility = value;
  }

  bool GetVisibility() const
  {
    return this->Visibility;
  }

  void SetBounds(double xmin, double xmax, double ymin, double ymax, double zmin, double zmax)
  {
    this->Bounds.Reset();
    this->Bounds.AddPoint(vtkMakeVec3(xmin, ymin, zmin));
    this->Bounds.AddPoint(vtkMakeVec3(xmax, ymax, zmax));
  }

  vtkBoundingBox GetBounds() const
  {
    return this->Bounds;
  }

  void Translate(double x, double y, double z)
  {
    this->Translation = vtkAdd(this->Translation, vtkMakeVec3(x, y, z));
  }

  vtkVec3 GetTranslation() const
  {
    return this->Translation;
  }

private:
  bool Visibility;
  vtkBoundingBox Bounds;
  vtkVec3 Translation;
};
