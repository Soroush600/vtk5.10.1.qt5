#pragma once

#include "vtkPolyDataAlgorithm.h"

class vtkPassThroughFilter : public vtkPolyDataAlgorithm
{
public:
  vtkPassThroughFilter()
    : PassCount(0)
  {
  }

  int GetPassCount() const
  {
    return this->PassCount;
  }

protected:
  void RequestData()
  {
    vtkPolyData* input = this->GetInputDataObject();
    this->Output.ShallowCopy(input);
    ++this->PassCount;
  }

  unsigned long GetInputMTime() const
  {
    vtkPolyData* input = this->GetInputDataObject();
    return input ? input->GetMTime() : 0;
  }

private:
  vtkPolyData* GetInputDataObject() const
  {
    vtkAlgorithmOutput* connection = this->GetInputConnection(0, 0);
    vtkPolyDataAlgorithm* producer = connection ? connection->GetProducer() : 0;
    return producer ? producer->GetOutput() : 0;
  }

  int PassCount;
};
