#pragma once

#include "vtkMatrix4x4.h"

#include <cmath>

class vtkTransform
{
public:
  vtkTransform()
  {
    this->Identity();
  }

  void Identity()
  {
    this->Matrix.Identity();
  }

  void Translate(double x, double y, double z)
  {
    vtkMatrix4x4 translation;
    translation.SetElement(0, 3, x);
    translation.SetElement(1, 3, y);
    translation.SetElement(2, 3, z);
    this->Concatenate(translation);
  }

  void Scale(double x, double y, double z)
  {
    vtkMatrix4x4 scale;
    scale.SetElement(0, 0, x);
    scale.SetElement(1, 1, y);
    scale.SetElement(2, 2, z);
    this->Concatenate(scale);
  }

  void RotateZ(double degrees)
  {
    const double radians = degrees * 3.14159265358979323846 / 180.0;
    const double c = std::cos(radians);
    const double s = std::sin(radians);
    vtkMatrix4x4 rotation;
    rotation.SetElement(0, 0, c);
    rotation.SetElement(0, 1, -s);
    rotation.SetElement(1, 0, s);
    rotation.SetElement(1, 1, c);
    this->Concatenate(rotation);
  }

  vtkVec3 TransformPoint(vtkVec3 point) const
  {
    return this->Matrix.MultiplyPoint(point);
  }

  const vtkMatrix4x4* GetMatrix() const
  {
    return &this->Matrix;
  }

private:
  void Concatenate(const vtkMatrix4x4& next)
  {
    this->Matrix = vtkMatrix4x4::Multiply(this->Matrix, next);
  }

  vtkMatrix4x4 Matrix;
};

