#pragma once

class vtkPolyDataAlgorithm;

class vtkAlgorithmOutput
{
public:
  vtkAlgorithmOutput() : Producer(0) {}

  void SetProducer(vtkPolyDataAlgorithm* producer)
  {
    this->Producer = producer;
  }

  vtkPolyDataAlgorithm* GetProducer() const
  {
    return this->Producer;
  }

private:
  vtkPolyDataAlgorithm* Producer;
};

