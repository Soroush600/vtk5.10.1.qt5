#pragma once

#include "vtkPolyData.h"

#include <vector>

class vtkPolyDataNormals
{
public:
  vtkPolyDataNormals() : Input(0) {}

  void SetInputData(vtkPolyData* input)
  {
    this->Input = input;
  }

  vtkPolyData* GetOutput()
  {
    return &this->Output;
  }

  void Update()
  {
    this->Output.Clear();
    if (!this->Input)
    {
      return;
    }

    for (int i = 0; i < this->Input->GetNumberOfPoints(); ++i)
    {
      const vtkVec3 p = this->Input->GetPoint(i);
      this->Output.AddPoint(p.x, p.y, p.z);
    }

    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      this->Output.AddTriangle(tri[0], tri[1], tri[2]);
    }

    std::vector<vtkVec3> sums(static_cast<size_t>(this->Input->GetNumberOfPoints()), vtkMakeVec3(0.0, 0.0, 0.0));
    for (int i = 0; i < this->Input->GetNumberOfTriangles(); ++i)
    {
      const std::array<int, 3>& tri = this->Input->GetTriangle(i);
      const vtkVec3 a = this->Input->GetPoint(tri[0]);
      const vtkVec3 b = this->Input->GetPoint(tri[1]);
      const vtkVec3 c = this->Input->GetPoint(tri[2]);
      const vtkVec3 edge1 = vtkSubtract(b, a);
      const vtkVec3 edge2 = vtkSubtract(c, a);
      const vtkVec3 faceNormal = vtkNormalize(vtkCross(edge1, edge2));
      for (int j = 0; j < 3; ++j)
      {
        const int id = tri[static_cast<size_t>(j)];
        sums[static_cast<size_t>(id)] = vtkAdd(sums[static_cast<size_t>(id)], faceNormal);
      }
    }

    for (size_t i = 0; i < sums.size(); ++i)
    {
      this->Output.AddPointNormal(vtkNormalize(sums[i]));
    }
  }

private:
  vtkPolyData* Input;
  vtkPolyData Output;
};

