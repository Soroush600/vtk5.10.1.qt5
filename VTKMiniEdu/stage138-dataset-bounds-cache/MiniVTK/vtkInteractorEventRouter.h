#pragma once

#include "vtkInteractorStyleTrackballCamera.h"

class vtkWidget;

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
      Widget(0),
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

  void SetWidget(vtkWidget* widget) { this->Widget = widget; }
  vtkWidget* GetWidget() const { return this->Widget; }

  EventType GetLastEventType() const { return this->LastEvent; }

  void RouteMouseButton(EventType eventType, int x, int y)
  {
    this->LastEvent = eventType;
    if (this->RouteWidgetEvent(eventType, x, y))
    {
      return;
    }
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
    if (this->RouteWidgetEvent(MouseMove, x, y))
    {
      return;
    }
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
      if (this->RouteWidgetEvent(MouseWheelForward, 0, 0))
      {
        return;
      }
      if (this->Style)
      {
        this->Style->OnMouseWheelForward();
      }
      return;
    }

    this->LastEvent = MouseWheelBackward;
    if (this->RouteWidgetEvent(MouseWheelBackward, 0, 0))
    {
      return;
    }
    if (this->Style)
    {
      this->Style->OnMouseWheelBackward();
    }
  }

private:
  bool RouteWidgetEvent(EventType eventType, int x, int y);

  vtkInteractorStyleTrackballCamera* Style;
  vtkWidget* Widget;
  EventType LastEvent;
};
