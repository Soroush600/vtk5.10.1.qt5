#pragma once

#include "vtkTypes.h"

class vtkProperty
{
public:
  enum RepresentationType
  {
    Surface,
    Wireframe,
    Points
  };

  vtkProperty()
    : Color(vtkMakeVec3(0.85, 0.85, 0.85)),
      Representation(Surface),
      LineWidth(1.0),
      PointSize(1.0),
      Opacity(1.0)
  {
  }

  void SetColor(double r, double g, double b)
  {
    this->Color = vtkMakeVec3(r, g, b);
  }

  vtkVec3 GetColor() const { return this->Color; }

  void SetRepresentationToSurface() { this->Representation = Surface; }
  void SetRepresentationToWireframe() { this->Representation = Wireframe; }
  void SetRepresentationToPoints() { this->Representation = Points; }
  RepresentationType GetRepresentation() const { return this->Representation; }

  void SetLineWidth(double value)
  {
    this->LineWidth = value > 0.0 ? value : 1.0;
  }

  double GetLineWidth() const { return this->LineWidth; }

  void SetPointSize(double value)
  {
    this->PointSize = value > 0.0 ? value : 1.0;
  }

  double GetPointSize() const { return this->PointSize; }

  void SetOpacity(double value)
  {
    if (value < 0.0)
    {
      value = 0.0;
    }
    if (value > 1.0)
    {
      value = 1.0;
    }
    this->Opacity = value;
  }

  double GetOpacity() const { return this->Opacity; }
  bool IsTranslucent() const { return this->Opacity < 1.0; }

private:
  vtkVec3 Color;
  RepresentationType Representation;
  double LineWidth;
  double PointSize;
  double Opacity;
};
