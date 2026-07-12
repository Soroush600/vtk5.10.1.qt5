#pragma once

#include "vtkPolyDataAlgorithm.h"

class vtkTriangleFilter : public vtkPolyDataAlgorithm
{
public:
  vtkTriangleFilter()
    : Input(0)
  {
  }

  void SetInputData(vtkPolyData* input)
  {
    if (this->Input != input)
    {
      this->Input = input;
      this->Modified();
    }
  }

  vtkPolyData* GetInput() const { return this->Input; }

protected:
  void RequestData()
  {
    this->Output.Clear();
    if (!this->Input)
    {
      return;
    }

    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 point = this->Input->GetPoint(i);
      this->Output.AddPoint(point.x, point.y, point.z);
    }
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& triangle = this->Input->GetTriangle(i);
      this->Output.AddTriangle(triangle[0], triangle[1], triangle[2]);
    }
    for (int i = 0; i < this->Input->GetNumberOfQuads(); ++i)
    {
      const std::array<int, 4>& quad = this->Input->GetQuad(i);
      this->Output.AddTriangle(quad[0], quad[1], quad[2]);
      this->Output.AddTriangle(quad[0], quad[2], quad[3]);
    }
  }

  unsigned long GetInputMTime() const
  {
    return this->Input ? this->Input->GetMTime() : 0;
  }

private:
  vtkPolyData* Input;
};
