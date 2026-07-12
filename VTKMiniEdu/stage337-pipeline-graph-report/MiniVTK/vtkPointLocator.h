#pragma once

#include "vtkTypes.h"
#include "vtkUnstructuredGrid.h"

#include <vector>

class vtkPointLocator
{
public:
  vtkPointLocator()
    : DataSet(0),
      ClosestPointDistance2(0.0)
  {
  }

  void SetDataSet(vtkUnstructuredGrid* dataSet)
  {
    this->DataSet = dataSet;
    this->Points.clear();
    this->ClosestPointDistance2 = 0.0;
  }

  vtkUnstructuredGrid* GetDataSet() const
  {
    return this->DataSet;
  }

  bool BuildLocator()
  {
    this->Points.clear();
    this->ClosestPointDistance2 = 0.0;
    if (!this->DataSet || this->DataSet->GetNumberOfPoints() <= 0)
    {
      return false;
    }
    for (int pointId = 0; pointId < this->DataSet->GetNumberOfPoints(); ++pointId)
    {
      this->Points.push_back(this->DataSet->GetPoint(pointId));
    }
    return true;
  }

  int GetNumberOfPoints() const
  {
    return static_cast<int>(this->Points.size());
  }

  vtkVec3 GetPoint(int pointId) const
  {
    if (pointId < 0 || pointId >= static_cast<int>(this->Points.size()))
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Points[static_cast<size_t>(pointId)];
  }

  int FindClosestPoint(double x, double y, double z)
  {
    if (this->Points.empty())
    {
      this->ClosestPointDistance2 = 0.0;
      return -1;
    }

    const vtkVec3 query = vtkMakeVec3(x, y, z);
    int bestPointId = 0;
    double bestDistance2 = this->ComputeDistance2(query, this->Points[0]);
    for (int pointId = 1; pointId < static_cast<int>(this->Points.size()); ++pointId)
    {
      const double distance2 = this->ComputeDistance2(query, this->Points[static_cast<size_t>(pointId)]);
      if (distance2 < bestDistance2)
      {
        bestDistance2 = distance2;
        bestPointId = pointId;
      }
    }

    this->ClosestPointDistance2 = bestDistance2;
    return bestPointId;
  }

  double GetClosestPointDistance2() const
  {
    return this->ClosestPointDistance2;
  }

private:
  double ComputeDistance2(vtkVec3 a, vtkVec3 b) const
  {
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    const double dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
  }

  vtkUnstructuredGrid* DataSet;
  std::vector<vtkVec3> Points;
  double ClosestPointDistance2;
};
