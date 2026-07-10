#pragma once

#include "vtkTypes.h"

#include <array>
#include <vector>

class vtkPolyData
{
public:
  void Clear()
  {
    this->Points.clear();
    this->Triangles.clear();
  }

  int AddPoint(double x, double y, double z)
  {
    this->Points.push_back(vtkMakeVec3(x, y, z));
    return static_cast<int>(this->Points.size() - 1);
  }

  void AddTriangle(int a, int b, int c)
  {
    this->Triangles.push_back({ { a, b, c } });
  }

  int GetNumberOfPoints() const
  {
    return static_cast<int>(this->Points.size());
  }

  int GetNumberOfTriangles() const
  {
    return static_cast<int>(this->Triangles.size());
  }

  vtkVec3 GetPoint(int index) const
  {
    return this->Points[static_cast<size_t>(index)];
  }

  const std::array<int, 3>& GetTriangle(int index) const
  {
    return this->Triangles[static_cast<size_t>(index)];
  }

private:
  std::vector<vtkVec3> Points;
  std::vector<std::array<int, 3> > Triangles;
};

