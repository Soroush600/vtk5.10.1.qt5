#pragma once

#include "vtkBoundingBox.h"
#include "vtkPolyDataMapper.h"
#include "vtkProp3D.h"
#include "vtkProperty.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkActor : public vtkProp3D
{
public:
  vtkActor()
    : Mapper(0),
      Selected(false),
      Visibility(true),
      Pickable(true),
      Dragable(true)
  {
  }
  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkActor") ||
      this->vtkProp3D::IsA(typeName);
  }

  void SetMapper(vtkPolyDataMapper* mapper) { this->Mapper = mapper; }
  vtkPolyDataMapper* GetMapper() const { return this->Mapper; }
  vtkProperty* GetProperty() { return &this->Property; }
  vtkProperty* GetHighlightProperty() { return &this->HighlightProperty; }
  vtkProperty* GetActiveProperty() { return this->Selected ? &this->HighlightProperty : &this->Property; }

  void SetSelected(bool selected) { this->Selected = selected; }
  bool GetSelected() const { return this->Selected; }
  void SetVisibility(bool visible) { this->Visibility = visible; }
  bool GetVisibility() const { return this->Visibility; }
  void SetPickable(bool pickable) { this->Pickable = pickable; }
  bool GetPickable() const { return this->Pickable; }
  void SetDragable(bool dragable) { this->Dragable = dragable; }
  bool GetDragable() const { return this->Dragable; }

  void SetHighlightColor(double r, double g, double b)
  {
    this->HighlightProperty.SetColor(r, g, b);
  }

  vtkBoundingBox GetBounds()
  {
    vtkBoundingBox worldBounds;
    if (!this->Visibility || !this->Mapper)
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
          worldBounds.AddPoint(this->GetTransform()->TransformPoint(corner));
        }
      }
    }
    return worldBounds;
  }

  void Render()
  {
    if (!this->Visibility)
    {
      return;
    }
    this->MarkRendered();
    if (this->Mapper)
    {
#ifdef _WIN32
      double matrix[16];
      this->GetTransform()->GetMatrix()->ToOpenGLColumnMajor(matrix);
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
  bool Selected;
  bool Visibility;
  bool Pickable;
  bool Dragable;
};
