#pragma once

#include "vtkClipPolyData.h"
#include "vtkPlaneWidget.h"

class vtkClipPlaneWidgetConnector
{
public:
  vtkClipPlaneWidgetConnector()
    : Widget(0)
    , Clipper(0)
  {
  }

  void SetPlaneWidget(vtkPlaneWidget* widget)
  {
    this->Widget = widget;
  }

  vtkPlaneWidget* GetPlaneWidget() const
  {
    return this->Widget;
  }

  void SetClipper(vtkClipPolyData* clipper)
  {
    this->Clipper = clipper;
  }

  vtkClipPolyData* GetClipper() const
  {
    return this->Clipper;
  }

  bool UpdateClipPlane()
  {
    if (!this->Widget || !this->Clipper)
    {
      return false;
    }

    const vtkVec3 origin = this->Widget->GetOrigin();
    const vtkVec3 normal = this->Widget->GetNormal();
    this->Clipper->SetPlane(origin.x, origin.y, origin.z, normal.x, normal.y, normal.z);
    return true;
  }

private:
  vtkPlaneWidget* Widget;
  vtkClipPolyData* Clipper;
};
