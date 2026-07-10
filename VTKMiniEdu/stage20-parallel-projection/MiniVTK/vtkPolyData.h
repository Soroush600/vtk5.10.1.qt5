#pragma once

#include "vtkBoundingBox.h"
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
    this->PointNormals.clear();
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

  int GetNumberOfPoints() const { return static_cast<int>(this->Points.size()); }
  int GetNumberOfTriangles() const { return static_cast<int>(this->Triangles.size()); }
  vtkVec3 GetPoint(int index) const { return this->Points[static_cast<size_t>(index)]; }
  const std::array<int, 3>& GetTriangle(int index) const { return this->Triangles[static_cast<size_t>(index)]; }

  void AddPointNormal(vtkVec3 normal)
  {
    this->PointNormals.push_back(normal);
  }

  void ClearPointNormals()
  {
    this->PointNormals.clear();
  }

  int GetNumberOfPointNormals() const
  {
    return static_cast<int>(this->PointNormals.size());
  }

  vtkVec3 GetPointNormal(int index) const
  {
    return this->PointNormals[static_cast<size_t>(index)];
  }

  vtkBoundingBox GetBounds() const
  {
    vtkBoundingBox bounds;
    for (size_t i = 0; i < this->Points.size(); ++i)
    {
      bounds.AddPoint(this->Points[i]);
    }
    return bounds;
  }

private:
  std::vector<vtkVec3> Points;
  std::vector<std::array<int, 3> > Triangles;
  std::vector<vtkVec3> PointNormals;
};
