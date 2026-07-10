#pragma once

#include "vtkPolyDataAlgorithm.h"

class vtkPipelineCacheInspector
{
public:
  vtkPipelineCacheInspector()
    : BuildTime(0)
    , AlgorithmMTime(0)
    , NeedsExecute(false)
    , Reason("not inspected")
  {
  }

  void Inspect(vtkPolyDataAlgorithm* algorithm)
  {
    if (!algorithm)
    {
      this->BuildTime = 0;
      this->AlgorithmMTime = 0;
      this->NeedsExecute = false;
      this->Reason = "no algorithm";
      return;
    }

    this->BuildTime = algorithm->GetBuildTime();
    this->AlgorithmMTime = algorithm->GetAlgorithmMTime();
    this->NeedsExecute = algorithm->IsPipelineOutOfDate();
    if (!this->NeedsExecute)
    {
      this->Reason = "cache valid";
    }
    else if (this->BuildTime < this->AlgorithmMTime)
    {
      this->Reason = "algorithm modified";
    }
    else
    {
      this->Reason = "input modified";
    }
  }

  unsigned long GetBuildTime() const
  {
    return this->BuildTime;
  }

  unsigned long GetAlgorithmMTime() const
  {
    return this->AlgorithmMTime;
  }

  bool GetNeedsExecute() const
  {
    return this->NeedsExecute;
  }

  const char* GetReason() const
  {
    return this->Reason;
  }

private:
  unsigned long BuildTime;
  unsigned long AlgorithmMTime;
  bool NeedsExecute;
  const char* Reason;
};
