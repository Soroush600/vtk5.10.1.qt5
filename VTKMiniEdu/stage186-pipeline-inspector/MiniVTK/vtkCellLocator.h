#pragma once

#include "vtkBoundingBox.h"
#include "vtkTypes.h"
#include "vtkUnstructuredGrid.h"

#include <vector>

class vtkCellLocator
{
public:
  vtkCellLocator()
    : DataSet(0)
  {
  }

  void SetDataSet(vtkUnstructuredGrid* dataSet)
  {
    this->DataSet = dataSet;
    this->CellBounds.clear();
  }

  vtkUnstructuredGrid* GetDataSet() const
  {
    return this->DataSet;
  }

  bool BuildLocator()
  {
    this->CellBounds.clear();
    if (!this->DataSet || this->DataSet->GetNumberOfCells() <= 0)
    {
      return false;
    }

    for (int cellId = 0; cellId < this->DataSet->GetNumberOfCells(); ++cellId)
    {
      vtkBoundingBox bounds;
      for (int localId = 0; localId < this->DataSet->GetNumberOfCellPoints(cellId); ++localId)
      {
        const int pointId = this->DataSet->GetCellPointId(cellId, localId);
        bounds.AddPoint(this->DataSet->GetPoint(pointId));
      }
      this->CellBounds.push_back(bounds);
    }
    return true;
  }

  int GetNumberOfCells() const
  {
    return static_cast<int>(this->CellBounds.size());
  }

  int FindCell(double x, double y, double z) const
  {
    const vtkVec3 point = vtkMakeVec3(x, y, z);
    for (int cellId = 0; cellId < static_cast<int>(this->CellBounds.size()); ++cellId)
    {
      if (this->ContainsPoint(this->CellBounds[static_cast<size_t>(cellId)], point))
      {
        return cellId;
      }
    }
    return -1;
  }

  vtkBoundingBox GetCellBounds(int cellId) const
  {
    if (cellId < 0 || cellId >= static_cast<int>(this->CellBounds.size()))
    {
      return vtkBoundingBox();
    }
    return this->CellBounds[static_cast<size_t>(cellId)];
  }

private:
  bool ContainsPoint(const vtkBoundingBox& bounds, vtkVec3 point) const
  {
    if (!bounds.IsValid())
    {
      return false;
    }
    const vtkVec3 minPoint = bounds.GetMin();
    const vtkVec3 maxPoint = bounds.GetMax();
    return point.x >= minPoint.x && point.x <= maxPoint.x &&
      point.y >= minPoint.y && point.y <= maxPoint.y &&
      point.z >= minPoint.z && point.z <= maxPoint.z;
  }

  vtkUnstructuredGrid* DataSet;
  std::vector<vtkBoundingBox> CellBounds;
};
