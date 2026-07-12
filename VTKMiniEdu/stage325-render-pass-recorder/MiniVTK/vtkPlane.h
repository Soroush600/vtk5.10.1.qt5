#pragma once

#include "vtkImplicitFunction.h"

class vtkPlane : public vtkImplicitFunction
{
public:
  vtkPlane()
    : Origin(vtkMakeVec3(0.0, 0.0, 0.0)),
      Normal(vtkMakeVec3(0.0, 0.0, 1.0))
  {
  }

  void SetOrigin(double x, double y, double z)
  {
    this->Origin = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetOrigin() const { return this->Origin; }

  void SetNormal(double x, double y, double z)
  {
    const vtkVec3 normal = vtkNormalize(vtkMakeVec3(x, y, z));
    if (vtkLength(normal) > 0.0)
    {
      this->Normal = normal;
    }
  }

  vtkVec3 GetNormal() const { return this->Normal; }

  double EvaluateFunction(vtkVec3 point) const
  {
    return vtkDot(vtkSubtract(point, this->Origin), this->Normal);
  }

private:
  vtkVec3 Origin;
  vtkVec3 Normal;
};
