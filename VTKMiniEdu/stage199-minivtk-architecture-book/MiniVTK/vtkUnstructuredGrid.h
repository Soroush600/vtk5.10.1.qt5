#pragma once

#include "vtkDataSet.h"
#include "vtkTypes.h"

#include <vector>

class vtkUnstructuredGrid : public vtkDataSet
{
public:
  vtkUnstructuredGrid()
    : MTime(this->NextTime())
    , BoundsCache()
    , BoundsCacheValid(false)
    , BoundsBuildTime(0)
    , BoundsComputeCount(0)
  {
  }

  static vtkUnstructuredGrid* New()
  {
    return new vtkUnstructuredGrid();
  }

  static vtkUnstructuredGrid* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkUnstructuredGrid"))
    {
      return static_cast<vtkUnstructuredGrid*>(object);
    }
    return 0;
  }

  int AddPoint(double x, double y, double z)
  {
    this->Points.push_back(vtkMakeVec3(x, y, z));
    this->Modified();
    return static_cast<int>(this->Points.size()) - 1;
  }

  vtkVec3 GetPoint(int pointId) const
  {
    if (pointId < 0 || pointId >= static_cast<int>(this->Points.size()))
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Points[static_cast<size_t>(pointId)];
  }

  int InsertNextCell(int cellType, int numberOfPointIds, const int* pointIds)
  {
    if (numberOfPointIds <= 0 || !pointIds)
    {
      return -1;
    }
    for (int i = 0; i < numberOfPointIds; ++i)
    {
      if (!this->IsValidPointId(pointIds[i]))
      {
        return -1;
      }
    }

    CellRecord cell;
    cell.Type = cellType;
    for (int i = 0; i < numberOfPointIds; ++i)
    {
      cell.PointIds.push_back(pointIds[i]);
    }
    this->Cells.push_back(cell);
    this->Modified();
    return static_cast<int>(this->Cells.size()) - 1;
  }

  int GetCellType(int cellId) const
  {
    if (!this->IsValidCellId(cellId))
    {
      return VTK_EMPTY_CELL;
    }
    return this->Cells[static_cast<size_t>(cellId)].Type;
  }

  int GetNumberOfCellPoints(int cellId) const
  {
    if (!this->IsValidCellId(cellId))
    {
      return 0;
    }
    return static_cast<int>(this->Cells[static_cast<size_t>(cellId)].PointIds.size());
  }

  int GetCellPointId(int cellId, int localPointId) const
  {
    if (!this->IsValidCellId(cellId))
    {
      return -1;
    }
    const CellRecord& cell = this->Cells[static_cast<size_t>(cellId)];
    if (localPointId < 0 || localPointId >= static_cast<int>(cell.PointIds.size()))
    {
      return -1;
    }
    return cell.PointIds[static_cast<size_t>(localPointId)];
  }

  int GetNumberOfPoints() const
  {
    return static_cast<int>(this->Points.size());
  }

  int GetNumberOfCells() const
  {
    return static_cast<int>(this->Cells.size());
  }

  vtkBoundingBox GetBounds() const
  {
    if (this->BoundsCacheValid)
    {
      return this->BoundsCache;
    }

    this->BoundsCache = vtkBoundingBox();
    for (size_t i = 0; i < this->Points.size(); ++i)
    {
      this->BoundsCache.AddPoint(this->Points[i]);
    }
    this->BoundsCacheValid = true;
    this->BoundsBuildTime = this->NextTime();
    ++this->BoundsComputeCount;
    return this->BoundsCache;
  }

  unsigned long GetBoundsBuildTime() const
  {
    return this->BoundsBuildTime;
  }

  int GetBoundsComputeCount() const
  {
    return this->BoundsComputeCount;
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  int GetDataObjectType() const
  {
    return VTK_UNSTRUCTURED_GRID;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkUnstructuredGrid") ||
      this->vtkDataSet::IsA(typeName);
  }

private:
  struct CellRecord
  {
    int Type;
    std::vector<int> PointIds;
  };

  bool IsValidPointId(int pointId) const
  {
    return pointId >= 0 && pointId < static_cast<int>(this->Points.size());
  }

  bool IsValidCellId(int cellId) const
  {
    return cellId >= 0 && cellId < static_cast<int>(this->Cells.size());
  }

  void Modified()
  {
    this->MTime = this->NextTime();
    this->BoundsCacheValid = false;
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 320000;
    return ++globalTime;
  }

  std::vector<vtkVec3> Points;
  std::vector<CellRecord> Cells;
  unsigned long MTime;
  mutable vtkBoundingBox BoundsCache;
  mutable bool BoundsCacheValid;
  mutable unsigned long BoundsBuildTime;
  mutable int BoundsComputeCount;
};
