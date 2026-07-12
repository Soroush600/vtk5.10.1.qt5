#pragma once

#include "vtkPolyDataAlgorithm.h"

class vtkTwoInputPolyDataFilter : public vtkPolyDataAlgorithm
{
public:
  vtkTwoInputPolyDataFilter()
    : LastInput0PointCount(0)
    , LastInput1PointCount(0)
  {
  }

  int GetInputPointCount(int port) const
  {
    if (port == 0)
    {
      return this->LastInput0PointCount;
    }
    if (port == 1)
    {
      return this->LastInput1PointCount;
    }
    return 0;
  }

protected:
  void RequestData()
  {
    vtkPolyData* input0 = this->GetInputDataObject(0);
    vtkPolyData* input1 = this->GetInputDataObject(1);

    this->LastInput0PointCount = input0 ? input0->GetNumberOfPoints() : 0;
    this->LastInput1PointCount = input1 ? input1->GetNumberOfPoints() : 0;

    this->Output.Clear();
    this->CopyInputPoints(input0);
    this->CopyInputPoints(input1);
  }

  unsigned long GetInputMTime() const
  {
    unsigned long mtime = 0;
    vtkPolyData* input0 = this->GetInputDataObject(0);
    vtkPolyData* input1 = this->GetInputDataObject(1);
    if (input0 && input0->GetMTime() > mtime)
    {
      mtime = input0->GetMTime();
    }
    if (input1 && input1->GetMTime() > mtime)
    {
      mtime = input1->GetMTime();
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

  void CopyInputPoints(vtkPolyData* input)
  {
    if (!input)
    {
      return;
    }
    for (int i = 0; i < input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = input->GetPoint(i);
      this->Output.AddPoint(point.x, point.y, point.z);
    }
  }

  int LastInput0PointCount;
  int LastInput1PointCount;
};
