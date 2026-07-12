#pragma once

class vtkPolyDataAlgorithm;

class vtkAlgorithmOutput
{
public:
  vtkAlgorithmOutput()
    : Producer(0)
    , Index(0)
  {
  }

  void SetProducer(vtkPolyDataAlgorithm* producer, int index = 0)
  {
    this->Producer = producer;
    this->Index = index;
  }

  vtkPolyDataAlgorithm* GetProducer() const
  {
    return this->Producer;
  }

  int GetIndex() const
  {
    return this->Index;
  }

private:
  vtkPolyDataAlgorithm* Producer;
  int Index;
};
