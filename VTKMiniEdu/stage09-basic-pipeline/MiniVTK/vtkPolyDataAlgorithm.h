#pragma once

#include "vtkAlgorithmOutput.h"
#include "vtkPolyData.h"

class vtkPolyDataAlgorithm
{
public:
  vtkPolyDataAlgorithm()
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
    this->RequestData();
  }

protected:
  virtual void RequestData() = 0;

  vtkPolyData Output;

private:
  vtkAlgorithmOutput OutputPort;
};

