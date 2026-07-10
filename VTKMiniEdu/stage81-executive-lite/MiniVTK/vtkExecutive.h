#pragma once

class vtkPolyDataAlgorithm;

class vtkExecutive
{
public:
  vtkExecutive()
    : Algorithm(0)
    , UpdateCount(0)
  {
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

  void Update();

private:
  vtkPolyDataAlgorithm* Algorithm;
  int UpdateCount;
};
