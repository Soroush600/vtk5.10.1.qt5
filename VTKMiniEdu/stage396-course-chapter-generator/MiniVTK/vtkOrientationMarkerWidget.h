#pragma once

#include "vtkAxesActor.h"

struct vtkViewportRect
{
  int XMin;
  int YMin;
  int XMax;
  int YMax;
};

class vtkOrientationMarkerWidget
{
public:
  vtkOrientationMarkerWidget()
    : Marker(0),
      Enabled(false),
      XMin(0.75),
      YMin(0.0),
      XMax(1.0),
      YMax(0.25)
  {
  }

  void SetOrientationMarker(vtkAxesActor* marker) { this->Marker = marker; }
  vtkAxesActor* GetOrientationMarker() const { return this->Marker; }

  void SetEnabled(bool value) { this->Enabled = value; }
  bool GetEnabled() const { return this->Enabled; }

  void SetViewport(double xmin, double ymin, double xmax, double ymax)
  {
    this->XMin = this->Clamp01(xmin);
    this->YMin = this->Clamp01(ymin);
    this->XMax = this->Clamp01(xmax);
    this->YMax = this->Clamp01(ymax);
    if (this->XMax < this->XMin)
    {
      const double tmp = this->XMin;
      this->XMin = this->XMax;
      this->XMax = tmp;
    }
    if (this->YMax < this->YMin)
    {
      const double tmp = this->YMin;
      this->YMin = this->YMax;
      this->YMax = tmp;
    }
  }

  vtkViewportRect GetViewportPixels(int width, int height) const
  {
    vtkViewportRect rect;
    rect.XMin = static_cast<int>(this->XMin * width);
    rect.YMin = static_cast<int>(this->YMin * height);
    rect.XMax = static_cast<int>(this->XMax * width);
    rect.YMax = static_cast<int>(this->YMax * height);
    return rect;
  }

private:
  double Clamp01(double value) const
  {
    if (value < 0.0) return 0.0;
    if (value > 1.0) return 1.0;
    return value;
  }

  vtkAxesActor* Marker;
  bool Enabled;
  double XMin;
  double YMin;
  double XMax;
  double YMax;
};
