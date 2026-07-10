#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkPolyData.h"

class vtkPolyDataAlgorithm
{
public:
  vtkPolyDataAlgorithm()
    : MTime(this->NextTime()),
      BuildTime(0),
      ExecuteCount(0)
  {
    this->OutputPort.SetProducer(this);
  }

  virtual ~vtkPolyDataAlgorithm() {}

  vtkAlgorithmOutput* GetOutputPort()
  {
    return &this->OutputPort;
  }

  vtkPolyData* GetOutput()
  {
    return &this->Output;
  }

  void Update()
  {
    const unsigned long inputTime = this->GetInputMTime();
    if (this->BuildTime >= this->MTime && this->BuildTime >= inputTime)
    {
      return;
    }
    this->RequestData();
    this->BuildTime = this->NextTime();
    ++this->ExecuteCount;
  }

  void Modified()
  {
    this->MTime = this->NextTime();
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  unsigned long GetBuildTime() const
  {
    return this->BuildTime;
  }

  int GetExecuteCount() const
  {
    return this->ExecuteCount;
  }

protected:
  virtual void RequestData() = 0;
  virtual unsigned long GetInputMTime() const
  {
    return 0;
  }

  vtkPolyData Output;

private:
  static unsigned long NextTime()
  {
    static unsigned long globalTime = 0;
    return ++globalTime;
  }

  unsigned long MTime;
  unsigned long BuildTime;
  int ExecuteCount;
  vtkAlgorithmOutput OutputPort;
};
