#pragma once

#include "vtkCommand.h"

class vtkCallbackCommand : public vtkCommand
{
public:
  typedef void (*CallbackType)(vtkObject* caller, unsigned long eventId, void* clientData, void* callData);

  static vtkCallbackCommand* New()
  {
    return new vtkCallbackCommand();
  }

  void SetCallback(CallbackType callback)
  {
    this->Callback = callback;
  }

  void SetClientData(void* clientData)
  {
    this->ClientData = clientData;
  }

  void Execute(vtkObject* caller, unsigned long eventId, void* callData)
  {
    if (this->Callback)
    {
      this->Callback(caller, eventId, this->ClientData, callData);
    }
  }

protected:
  vtkCallbackCommand() : Callback(0), ClientData(0) {}
  virtual ~vtkCallbackCommand() {}

private:
  CallbackType Callback;
  void* ClientData;
};
