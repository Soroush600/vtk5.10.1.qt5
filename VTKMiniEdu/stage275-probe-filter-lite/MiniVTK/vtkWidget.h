#pragma once

#include "vtkInteractorEventRouter.h"

class vtkWidget
{
public:
  vtkWidget()
    : Enabled(false),
      ConsumeEvents(false),
      HandledEventCount(0)
  {
  }

  void SetEnabled(bool value) { this->Enabled = value; }
  bool GetEnabled() const { return this->Enabled; }

  void SetConsumeEvents(bool value) { this->ConsumeEvents = value; }
  bool GetConsumeEvents() const { return this->ConsumeEvents; }

  int GetHandledEventCount() const { return this->HandledEventCount; }

  bool HandleEvent(vtkInteractorEventRouter::EventType eventType, int x, int y)
  {
    (void)eventType;
    (void)x;
    (void)y;
    if (!this->Enabled)
    {
      return false;
    }
    ++this->HandledEventCount;
    return this->ConsumeEvents;
  }

private:
  bool Enabled;
  bool ConsumeEvents;
  int HandledEventCount;
};

inline bool vtkInteractorEventRouter::RouteWidgetEvent(EventType eventType, int x, int y)
{
  return this->Widget ? this->Widget->HandleEvent(eventType, x, y) : false;
}
