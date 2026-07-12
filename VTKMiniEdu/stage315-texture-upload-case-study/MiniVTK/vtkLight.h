#pragma once

#include "vtkTypes.h"

class vtkLight
{
public:
  vtkLight()
    : Position(vtkMakeVec3(0.0, -1.0, 1.0)),
      Color(vtkMakeVec3(1.0, 1.0, 1.0)),
      Intensity(1.0)
  {
  }

  void SetPosition(double x, double y, double z)
  {
    this->Position = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetPosition() const { return this->Position; }

  void SetColor(double r, double g, double b)
  {
    this->Color = vtkMakeVec3(r, g, b);
  }

  vtkVec3 GetColor() const { return this->Color; }

  void SetIntensity(double value)
  {
    this->Intensity = value < 0.0 ? 0.0 : value;
  }

  double GetIntensity() const { return this->Intensity; }

private:
  vtkVec3 Position;
  vtkVec3 Color;
  double Intensity;
};

