#pragma once

#include "vtkProp.h"
#include "vtkTransform.h"

class vtkProp3D : public vtkProp
{
public:
  vtkProp3D()
    : vtkProp()
  {
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkProp3D") ||
      this->vtkProp::IsA(typeName);
  }

  vtkTransform* GetTransform()
  {
    return &this->Transform;
  }

  const vtkTransform* GetTransform() const
  {
    return &this->Transform;
  }

private:
  vtkTransform Transform;
};
