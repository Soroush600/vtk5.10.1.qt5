#pragma once

#include "vtkPipelineRequest.h"

class vtkPolyDataAlgorithm;

class vtkExecutive
{
public:
  vtkExecutive()
    : Algorithm(0)
    , UpdateCount(0)
    , LastRequest()
  {
    this->LastRequest.SetRequestType(VTK_REQUEST_NONE);
  }

  void SetAlgorithm(vtkPolyDataAlgorithm* algorithm)
  {
    this->Algorithm = algorithm;
  }

  vtkPolyDataAlgorithm* GetAlgorithm() const
  {
    return this->Algorithm;
  }

  int GetUpdateCount() const
  {
    return this->UpdateCount;
  }

  int GetLastRequestType() const
  {
    return this->LastRequest.GetRequestType();
  }

  const vtkPipelineRequest& GetLastRequest() const
  {
    return this->LastRequest;
  }

  void Update();

private:
  vtkPolyDataAlgorithm* Algorithm;
  int UpdateCount;
  vtkPipelineRequest LastRequest;
};
