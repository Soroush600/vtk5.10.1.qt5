#pragma once

#include "vtkPolyDataAlgorithm.h"

class vtkAppendPolyData : public vtkPolyDataAlgorithm
{
public:
  vtkAppendPolyData()
  {
  }

protected:
  void RequestData()
  {
    this->Output.Clear();
    this->AppendInput(0);
    this->AppendInput(1);
  }

  unsigned long GetInputMTime() const
  {
    unsigned long mtime = 0;
    for (int port = 0; port < 2; ++port)
    {
      vtkPolyData* input = this->GetInputDataObject(port);
      if (input && input->GetMTime() > mtime)
      {
        mtime = input->GetMTime();
      }
    }
    return mtime;
  }

private:
  vtkPolyData* GetInputDataObject(int port) const
  {
    vtkAlgorithmOutput* connection = this->GetInputConnection(port, 0);
    vtkPolyDataAlgorithm* producer = connection ? connection->GetProducer() : 0;
    return producer ? producer->GetOutput() : 0;
  }

  void AppendInput(int port)
  {
    vtkPolyData* input = this->GetInputDataObject(port);
    if (!input)
    {
      return;
    }

    const int pointOffset = this->Output.GetNumberOfPoints();
    for (int i = 0; i < input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = input->GetPoint(i);
      this->Output.AddPoint(point.x, point.y, point.z);
    }

    for (int i = 0; i < input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = input->GetTriangle(i);
      this->Output.AddTriangle(
        triangle[0] + pointOffset,
        triangle[1] + pointOffset,
        triangle[2] + pointOffset);
    }
  }
};
