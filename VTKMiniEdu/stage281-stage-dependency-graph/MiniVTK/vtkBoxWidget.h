#pragma once

#include "vtkBoundingBox.h"
#include "vtkWidget.h"
#include "vtkWidgetRepresentation.h"

class vtkBoxWidget : public vtkWidget
{
public:
  vtkBoxWidget()
    : Dragging(false),
      LastX(0),
      LastY(0),
      Translation(vtkMakeVec3(0.0, 0.0, 0.0)),
      Representation(0)
  {
  }

  void SetBounds(double xmin, double xmax, double ymin, double ymax, double zmin, double zmax)
  {
    this->Bounds.Reset();
    this->Bounds.AddPoint(vtkMakeVec3(xmin, ymin, zmin));
    this->Bounds.AddPoint(vtkMakeVec3(xmax, ymax, zmax));
  }

  vtkBoundingBox GetBounds() const { return this->Bounds; }
  vtkVec3 GetTranslation() const { return this->Translation; }
  bool GetDragging() const { return this->Dragging; }
  void SetRepresentation(vtkWidgetRepresentation* representation) { this->Representation = representation; }
  vtkWidgetRepresentation* GetRepresentation() const { return this->Representation; }

  bool HandleEvent(vtkInteractorEventRouter::EventType eventType, int x, int y)
  {
    if (!this->GetEnabled())
    {
      return false;
    }

    if (eventType == vtkInteractorEventRouter::LeftButtonPress)
    {
      this->Dragging = true;
      this->LastX = x;
      this->LastY = y;
    }
    else if (eventType == vtkInteractorEventRouter::MouseMove && this->Dragging)
    {
      this->Translation = vtkAdd(this->Translation,
        vtkMakeVec3(static_cast<double>(x - this->LastX),
          static_cast<double>(y - this->LastY), 0.0));
      if (this->Representation)
      {
        this->Representation->Translate(
          static_cast<double>(x - this->LastX),
          static_cast<double>(y - this->LastY),
          0.0);
      }
      this->LastX = x;
      this->LastY = y;
    }
    else if (eventType == vtkInteractorEventRouter::LeftButtonRelease)
    {
      this->Dragging = false;
    }

    return this->vtkWidget::HandleEvent(eventType, x, y);
  }

private:
  vtkBoundingBox Bounds;
  bool Dragging;
  int LastX;
  int LastY;
  vtkVec3 Translation;
  vtkWidgetRepresentation* Representation;
};
