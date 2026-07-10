#pragma once

#include "vtkInteractorStyleTrackballCamera.h"

class vtkInteractorEventRouter
{
public:
  enum EventType
  {
    NoEvent = 0,
    LeftButtonPress,
    LeftButtonRelease,
    MouseMove,
    MouseWheelForward,
    MouseWheelBackward
  };

  vtkInteractorEventRouter()
    : Style(0),
      LastEvent(NoEvent)
  {
  }

  void SetInteractorStyle(vtkInteractorStyleTrackballCamera* style)
  {
    this->Style = style;
  }

  vtkInteractorStyleTrackballCamera* GetInteractorStyle() const
  {
    return this->Style;
  }

  EventType GetLastEventType() const { return this->LastEvent; }

  void RouteMouseButton(EventType eventType, int x, int y)
  {
    this->LastEvent = eventType;
    if (!this->Style)
    {
      return;
    }
    if (eventType == LeftButtonPress)
    {
      this->Style->OnLeftButtonDown(x, y);
    }
    else if (eventType == LeftButtonRelease)
    {
      this->Style->OnLeftButtonUp(x, y);
    }
  }

  void RouteMouseMove(int x, int y)
  {
    this->LastEvent = MouseMove;
    if (this->Style)
    {
      this->Style->OnMouseMove(x, y);
    }
  }

  void RouteMouseWheel(int delta)
  {
    if (delta > 0)
    {
      this->LastEvent = MouseWheelForward;
      if (this->Style)
      {
        this->Style->OnMouseWheelForward();
      }
      return;
    }

    this->LastEvent = MouseWheelBackward;
    if (this->Style)
    {
      this->Style->OnMouseWheelBackward();
    }
  }

private:
  vtkInteractorStyleTrackballCamera* Style;
  EventType LastEvent;
};
