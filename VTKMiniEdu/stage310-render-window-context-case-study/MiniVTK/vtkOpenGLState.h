#pragma once

#include "vtkProperty.h"

#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#endif

class vtkOpenGLState
{
public:
  vtkOpenGLState()
  {
    this->Reset();
  }

  void Reset()
  {
    this->Valid = false;
    this->Color = vtkMakeVec3(0.0, 0.0, 0.0);
    this->Representation = vtkProperty::Surface;
    this->LineWidth = 1.0;
    this->PointSize = 1.0;
    this->ApplyCount = 0;
    this->BlendValid = false;
    this->BlendEnabled = false;
    this->BlendApplyCount = 0;
  }

  void ApplyProperty(vtkProperty* property)
  {
    if (!property)
    {
      return;
    }

    const vtkVec3 color = property->GetColor();
    const vtkProperty::RepresentationType representation = property->GetRepresentation();
    const double lineWidth = property->GetLineWidth();
    const double pointSize = property->GetPointSize();
    if (this->Valid &&
      this->SameColor(color) &&
      this->Representation == representation &&
      this->LineWidth == lineWidth &&
      this->PointSize == pointSize)
    {
      return;
    }

    this->Color = color;
    this->Representation = representation;
    this->LineWidth = lineWidth;
    this->PointSize = pointSize;
    this->Valid = true;
    ++this->ApplyCount;

#ifdef _WIN32
    glColor3d(color.x, color.y, color.z);
    glLineWidth(static_cast<GLfloat>(lineWidth));
    glPointSize(static_cast<GLfloat>(pointSize));
    if (representation == vtkProperty::Wireframe)
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else if (representation == vtkProperty::Points)
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
    }
    else
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
#endif
  }

  int GetApplyCount() const { return this->ApplyCount; }
  vtkVec3 GetColor() const { return this->Color; }
  vtkProperty::RepresentationType GetPolygonMode() const { return this->Representation; }
  double GetLineWidth() const { return this->LineWidth; }
  double GetPointSize() const { return this->PointSize; }
  void SetBlendEnabled(bool enabled)
  {
    if (this->BlendValid && this->BlendEnabled == enabled)
    {
      return;
    }

    this->BlendEnabled = enabled;
    this->BlendValid = true;
    ++this->BlendApplyCount;

#ifdef _WIN32
    if (enabled)
    {
      glEnable(GL_BLEND);
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    else
    {
      glDisable(GL_BLEND);
    }
#endif
  }

  bool GetBlendEnabled() const { return this->BlendEnabled; }
  int GetBlendApplyCount() const { return this->BlendApplyCount; }

private:
  bool SameColor(vtkVec3 color) const
  {
    return this->Color.x == color.x &&
      this->Color.y == color.y &&
      this->Color.z == color.z;
  }

  bool Valid;
  vtkVec3 Color;
  vtkProperty::RepresentationType Representation;
  double LineWidth;
  double PointSize;
  int ApplyCount;
  bool BlendValid;
  bool BlendEnabled;
  int BlendApplyCount;
};
