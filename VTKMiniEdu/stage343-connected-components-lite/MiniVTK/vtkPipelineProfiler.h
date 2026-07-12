#pragma once

#include "vtkPolyDataAlgorithm.h"

#include <chrono>

class vtkPipelineProfiler
{
public:
  vtkPipelineProfiler()
    : ProfiledAlgorithm(0)
    , ExecutionCount(0)
    , LastElapsedSeconds(0.0)
    , TotalElapsedSeconds(0.0)
  {
  }

  bool ProfileUpdate(vtkPolyDataAlgorithm* algorithm)
  {
    this->ProfiledAlgorithm = algorithm;
    if (!algorithm)
    {
      this->LastElapsedSeconds = 0.0;
      return false;
    }

    const std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    algorithm->Update();
    const std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    this->LastElapsedSeconds = std::chrono::duration<double>(end - begin).count();
    this->TotalElapsedSeconds += this->LastElapsedSeconds;
    ++this->ExecutionCount;
    return true;
  }

  vtkPolyDataAlgorithm* GetProfiledAlgorithm() const
  {
    return this->ProfiledAlgorithm;
  }

  int GetExecutionCount() const
  {
    return this->ExecutionCount;
  }

  double GetLastElapsedSeconds() const
  {
    return this->LastElapsedSeconds;
  }

  double GetTotalElapsedSeconds() const
  {
    return this->TotalElapsedSeconds;
  }

  void Reset()
  {
    this->ProfiledAlgorithm = 0;
    this->ExecutionCount = 0;
    this->LastElapsedSeconds = 0.0;
    this->TotalElapsedSeconds = 0.0;
  }

private:
  vtkPolyDataAlgorithm* ProfiledAlgorithm;
  int ExecutionCount;
  double LastElapsedSeconds;
  double TotalElapsedSeconds;
};
