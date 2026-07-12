#pragma once

#include "vtkCommand.h"
#include "vtkPolyDataAlgorithm.h"

class vtkProgressForwarder : public vtkCommand
{
public:
  vtkProgressForwarder()
    : Target(0)
    , Start(0.0)
    , End(1.0)
  {
  }

  void SetTarget(vtkPolyDataAlgorithm* target)
  {
    this->Target = target;
  }

  void SetRange(double start, double end)
  {
    this->Start = start;
    this->End = end;
  }

  void Execute(vtkObject*, unsigned long eventId, void* callData)
  {
    if (eventId != vtkCommand::ProgressEvent || !callData || !this->Target)
    {
      return;
    }

    const double childProgress = *static_cast<double*>(callData);
    const double mappedProgress = this->Start + (this->End - this->Start) * childProgress;
    this->Target->UpdateProgress(mappedProgress);
  }

private:
  vtkPolyDataAlgorithm* Target;
  double Start;
  double End;
};
