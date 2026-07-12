#pragma once

#include "vtkTypes.h"

class vtkImplicitFunction
{
public:
  virtual ~vtkImplicitFunction() {}
  virtual double EvaluateFunction(vtkVec3 point) const = 0;
};
