#pragma once

#include "vtkPolyDataMapper.h"
#include "vtkProperty.h"
#include "vtkTransform.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkActor
{
public:
  vtkActor() : Mapper(0) {}
  void SetMapper(vtkPolyDataMapper* mapper) { this->Mapper = mapper; }
  vtkPolyDataMapper* GetMapper() const { return this->Mapper; }
  vtkProperty* GetProperty() { return &this->Property; }
  vtkTransform* GetTransform() { return &this->Transform; }

  void Render()
  {
    if (this->Mapper)
    {
#ifdef _WIN32
      double matrix[16];
      this->Transform.GetMatrix()->ToOpenGLColumnMajor(matrix);
      glPushMatrix();
      glMultMatrixd(matrix);
#endif
      this->Mapper->Render(&this->Property);
#ifdef _WIN32
      glPopMatrix();
#endif
    }
  }

private:
  vtkPolyDataMapper* Mapper;
  vtkProperty Property;
  vtkTransform Transform;
};
