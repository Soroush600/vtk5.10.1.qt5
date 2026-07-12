#pragma once

#include "vtkProperty.h"
#include "vtkTypes.h"

class vtkPropertyEditorLite
{
public:
  vtkPropertyEditorLite()
    : Property(0),
      Color(vtkMakeVec3(1.0, 1.0, 1.0)),
      LineWidth(1.0),
      PointSize(1.0),
      Representation(vtkProperty::Surface)
  {
  }

  void SetProperty(vtkProperty* property)
  {
    this->Property = property;
  }

  vtkProperty* GetProperty() const
  {
    return this->Property;
  }

  void SetColor(double r, double g, double b)
  {
    this->Color = vtkMakeVec3(r, g, b);
  }

  void SetLineWidth(double value)
  {
    this->LineWidth = value;
  }

  void SetPointSize(double value)
  {
    this->PointSize = value;
  }

  void SetRepresentation(vtkProperty::RepresentationType representation)
  {
    this->Representation = representation;
  }

  bool Apply()
  {
    if (!this->Property)
    {
      return false;
    }

    this->Property->SetColor(this->Color.x, this->Color.y, this->Color.z);
    this->Property->SetLineWidth(this->LineWidth);
    this->Property->SetPointSize(this->PointSize);

    if (this->Representation == vtkProperty::Wireframe)
    {
      this->Property->SetRepresentationToWireframe();
    }
    else if (this->Representation == vtkProperty::Points)
    {
      this->Property->SetRepresentationToPoints();
    }
    else
    {
      this->Property->SetRepresentationToSurface();
    }
    return true;
  }

private:
  vtkProperty* Property;
  vtkVec3 Color;
  double LineWidth;
  double PointSize;
  vtkProperty::RepresentationType Representation;
};
