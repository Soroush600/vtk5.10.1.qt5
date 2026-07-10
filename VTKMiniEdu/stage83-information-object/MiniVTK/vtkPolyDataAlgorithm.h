#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkExecutive.h"
#include "vtkObject.h"
#include "vtkPolyData.h"

class vtkPolyDataAlgorithm : public vtkObject
{
public:
  vtkPolyDataAlgorithm()
    : BuildTime(0),
      ExecuteCount(0)
  {
    this->OutputPort.SetProducer(this);
    this->Executive.SetAlgorithm(this);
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
    this->Executive.Update();
  }

  vtkExecutive* GetExecutive()
  {
    return &this->Executive;
  }

  void UpdateInternal()
  {
    const unsigned long inputTime = this->GetInputMTime();
    if (this->BuildTime >= this->GetMTime() && this->BuildTime >= inputTime)
    {
      return;
    }
    this->RequestData();
    this->BuildTime = this->NextTime();
    ++this->ExecuteCount;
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
  unsigned long BuildTime;
  int ExecuteCount;
  vtkAlgorithmOutput OutputPort;
  vtkExecutive Executive;
};

inline void vtkExecutive::Update()
{
  ++this->UpdateCount;
  this->LastRequest.SetRequestType(VTK_REQUEST_DATA);
  this->LastRequest.GetInformation()->Clear();
  this->LastRequest.GetInformation()->SetString("request-name", "REQUEST_DATA");
  if (this->Algorithm)
  {
    this->Algorithm->UpdateInternal();
  }
}
