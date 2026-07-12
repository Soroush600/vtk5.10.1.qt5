#pragma once

#include "vtkCommand.h"
#include "vtkPolyDataAlgorithm.h"

class vtkErrorForwarder : public vtkCommand
{
public:
  vtkErrorForwarder()
    : Target(0)
  {
  }

  void SetTarget(vtkPolyDataAlgorithm* target)
  {
    this->Target = target;
  }

  void Execute(vtkObject*, unsigned long eventId, void* callData)
  {
    if (eventId != vtkCommand::ErrorEvent || !this->Target)
    {
      return;
    }

    const char* message = callData ? static_cast<const char*>(callData) : "";
    this->Target->ReportError(message);
  }

private:
  vtkPolyDataAlgorithm* Target;
};
