#pragma once

#include "vtkBoundingBox.h"
#include "vtkPolyDataMapper.h"
#include "vtkProp.h"
#include "vtkProperty.h"
#include "vtkTransform.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkActor : public vtkProp
{
public:
  vtkActor() : Mapper(0), Selected(false) {}
  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkActor") ||
      this->vtkProp::IsA(typeName);
  }

  void SetMapper(vtkPolyDataMapper* mapper) { this->Mapper = mapper; }
  vtkPolyDataMapper* GetMapper() const { return this->Mapper; }
  vtkProperty* GetProperty() { return &this->Property; }
  vtkProperty* GetHighlightProperty() { return &this->HighlightProperty; }
  vtkProperty* GetActiveProperty() { return this->Selected ? &this->HighlightProperty : &this->Property; }
  vtkTransform* GetTransform() { return &this->Transform; }

  void SetSelected(bool selected) { this->Selected = selected; }
  bool GetSelected() const { return this->Selected; }

  void SetHighlightColor(double r, double g, double b)
  {
    this->HighlightProperty.SetColor(r, g, b);
  }

  vtkBoundingBox GetBounds()
  {
    vtkBoundingBox worldBounds;
    if (!this->Mapper)
    {
      return worldBounds;
    }
    this->Mapper->Update();
    vtkPolyData* data = this->Mapper->GetInput();
    if (!data)
    {
      return worldBounds;
    }

    const vtkBoundingBox local = data->GetBounds();
    if (!local.IsValid())
    {
      return worldBounds;
    }

    const vtkVec3 min = local.GetMin();
    const vtkVec3 max = local.GetMax();
    for (int ix = 0; ix < 2; ++ix)
    {
      for (int iy = 0; iy < 2; ++iy)
      {
        for (int iz = 0; iz < 2; ++iz)
        {
          const vtkVec3 corner = vtkMakeVec3(
            ix ? max.x : min.x,
            iy ? max.y : min.y,
            iz ? max.z : min.z);
          worldBounds.AddPoint(this->Transform.TransformPoint(corner));
        }
      }
    }
    return worldBounds;
  }

  void Render()
  {
    this->MarkRendered();
    if (this->Mapper)
    {
#ifdef _WIN32
      double matrix[16];
      this->Transform.GetMatrix()->ToOpenGLColumnMajor(matrix);
      glPushMatrix();
      glMultMatrixd(matrix);
#endif
      this->Mapper->Render(this->GetActiveProperty());
#ifdef _WIN32
      glPopMatrix();
#endif
    }
  }

private:
  vtkPolyDataMapper* Mapper;
  vtkProperty Property;
  vtkProperty HighlightProperty;
  vtkTransform Transform;
  bool Selected;
};
