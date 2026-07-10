#pragma once

#include "vtkWidget.h"
#include "vtkWidgetRepresentation.h"

class vtkHandleWidget : public vtkWidget
{
public:
  vtkHandleWidget()
    : Position(vtkMakeVec3(0.0, 0.0, 0.0))
    , Dragging(false)
    , LastX(0)
    , LastY(0)
    , Representation(0)
  {
  }

  void SetPosition(double x, double y, double z)
  {
    this->Position = vtkMakeVec3(x, y, z);
  }

  vtkVec3 GetPosition() const
  {
    return this->Position;
  }

  bool GetDragging() const
  {
    return this->Dragging;
  }

  void SetRepresentation(vtkWidgetRepresentation* representation)
  {
    this->Representation = representation;
  }

  vtkWidgetRepresentation* GetRepresentation() const
  {
    return this->Representation;
  }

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
      const double dx = static_cast<double>(x - this->LastX);
      const double dy = static_cast<double>(y - this->LastY);
      this->Position = vtkAdd(this->Position, vtkMakeVec3(dx, dy, 0.0));
      if (this->Representation)
      {
        this->Representation->Translate(dx, dy, 0.0);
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
  vtkVec3 Position;
  bool Dragging;
  int LastX;
  int LastY;
  vtkWidgetRepresentation* Representation;
};
