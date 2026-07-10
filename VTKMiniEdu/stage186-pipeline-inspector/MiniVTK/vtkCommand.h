#pragma once

#include "vtkObjectBase.h"

class vtkObject;

class vtkCommand : public vtkObjectBase
{
public:
  enum EventIds
  {
    ModifiedEvent = 1,
    RenderEvent = 2,
    MouseMoveEvent = 3,
    ProgressEvent = 4,
    ErrorEvent = 5,
    WarningEvent = 6
  };

  static vtkCommand* New()
  {
    return new vtkCommand();
  }

  virtual void Execute(vtkObject* caller, unsigned long eventId, void* callData)
  {
    (void)caller;
    (void)eventId;
    (void)callData;
  }

protected:
  vtkCommand() {}
  virtual ~vtkCommand() {}
};
