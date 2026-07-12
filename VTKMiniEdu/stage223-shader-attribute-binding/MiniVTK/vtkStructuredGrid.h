#pragma once

#include "vtkDataSet.h"
#include "vtkTypes.h"

#include <vector>

class vtkStructuredGrid : public vtkDataSet
{
public:
  vtkStructuredGrid()
    : MTime(this->NextTime())
  {
    this->Dimensions[0] = 0;
    this->Dimensions[1] = 0;
    this->Dimensions[2] = 0;
  }

  static vtkStructuredGrid* New()
  {
    return new vtkStructuredGrid();
  }

  static vtkStructuredGrid* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkStructuredGrid"))
    {
      return static_cast<vtkStructuredGrid*>(object);
    }
    return 0;
  }

  bool AllocatePoints(int x, int y, int z)
  {
    if (x <= 0 || y <= 0 || z <= 0)
    {
      this->Clear();
      return false;
    }
    this->Dimensions[0] = x;
    this->Dimensions[1] = y;
    this->Dimensions[2] = z;
    this->Points.assign(static_cast<size_t>(this->GetNumberOfPoints()), vtkMakeVec3(0.0, 0.0, 0.0));
    this->Modified();
    return true;
  }

  int GetDimension(int axis) const
  {
    if (axis < 0 || axis > 2)
    {
      return 0;
    }
    return this->Dimensions[axis];
  }

  int ComputePointId(int i, int j, int k) const
  {
    if (i < 0 || j < 0 || k < 0 ||
      i >= this->Dimensions[0] || j >= this->Dimensions[1] || k >= this->Dimensions[2])
    {
      return -1;
    }
    return (k * this->Dimensions[1] + j) * this->Dimensions[0] + i;
  }

  int ComputeCellId(int i, int j, int k) const
  {
    const int xCells = this->GetCellDimension(0);
    const int yCells = this->GetCellDimension(1);
    const int zCells = this->GetCellDimension(2);
    if (i < 0 || j < 0 || k < 0 ||
      i >= xCells || j >= yCells || k >= zCells)
    {
      return -1;
    }
    return (k * yCells + j) * xCells + i;
  }

  int GetCellPointId(int cellId, int corner) const
  {
    if (cellId < 0 || cellId >= this->GetNumberOfCells() || corner < 0 || corner >= 8)
    {
      return -1;
    }

    int i = 0;
    int j = 0;
    int k = 0;
    if (!this->ComputeCellStructuredIndex(cellId, i, j, k))
    {
      return -1;
    }

    const int cornerOffsets[8][3] = {
      { 0, 0, 0 },
      { 1, 0, 0 },
      { 1, 1, 0 },
      { 0, 1, 0 },
      { 0, 0, 1 },
      { 1, 0, 1 },
      { 1, 1, 1 },
      { 0, 1, 1 }
    };

    return this->ComputePointId(
      i + cornerOffsets[corner][0],
      j + cornerOffsets[corner][1],
      k + cornerOffsets[corner][2]);
  }

  std::vector<int> GetPointCellIds(int pointId) const
  {
    std::vector<int> cellIds;
    int i = 0;
    int j = 0;
    int k = 0;
    if (!this->ComputePointStructuredIndex(pointId, i, j, k))
    {
      return cellIds;
    }

    for (int ck = k - 1; ck <= k; ++ck)
    {
      for (int cj = j - 1; cj <= j; ++cj)
      {
        for (int ci = i - 1; ci <= i; ++ci)
        {
          const int cellId = this->ComputeCellId(ci, cj, ck);
          if (cellId >= 0)
          {
            cellIds.push_back(cellId);
          }
        }
      }
    }
    return cellIds;
  }

  bool SetPoint(int i, int j, int k, double x, double y, double z)
  {
    const int pointId = this->ComputePointId(i, j, k);
    if (pointId < 0 || pointId >= static_cast<int>(this->Points.size()))
    {
      return false;
    }
    this->Points[static_cast<size_t>(pointId)] = vtkMakeVec3(x, y, z);
    this->Modified();
    return true;
  }

  vtkVec3 GetPoint(int i, int j, int k) const
  {
    const int pointId = this->ComputePointId(i, j, k);
    if (pointId < 0 || pointId >= static_cast<int>(this->Points.size()))
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return this->Points[static_cast<size_t>(pointId)];
  }

  int GetNumberOfPoints() const
  {
    if (!this->HasValidDimensions())
    {
      return 0;
    }
    return this->Dimensions[0] * this->Dimensions[1] * this->Dimensions[2];
  }

  int GetNumberOfCells() const
  {
    if (!this->HasValidDimensions())
    {
      return 0;
    }
    const int xCells = this->Dimensions[0] > 1 ? this->Dimensions[0] - 1 : 0;
    const int yCells = this->Dimensions[1] > 1 ? this->Dimensions[1] - 1 : 0;
    const int zCells = this->Dimensions[2] > 1 ? this->Dimensions[2] - 1 : 1;
    return xCells * yCells * zCells;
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

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  int GetDataObjectType() const
  {
    return VTK_STRUCTURED_GRID;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkStructuredGrid") ||
      this->vtkDataSet::IsA(typeName);
  }

private:
  bool HasValidDimensions() const
  {
    return this->Dimensions[0] > 0 && this->Dimensions[1] > 0 && this->Dimensions[2] > 0;
  }

  int GetCellDimension(int axis) const
  {
    if (axis < 0 || axis > 2 || !this->HasValidDimensions())
    {
      return 0;
    }
    if (axis == 2 && this->Dimensions[2] == 1)
    {
      return 1;
    }
    return this->Dimensions[axis] > 1 ? this->Dimensions[axis] - 1 : 0;
  }

  bool ComputeCellStructuredIndex(int cellId, int& i, int& j, int& k) const
  {
    const int xCells = this->GetCellDimension(0);
    const int yCells = this->GetCellDimension(1);
    if (cellId < 0 || cellId >= this->GetNumberOfCells() || xCells <= 0 || yCells <= 0)
    {
      return false;
    }
    i = cellId % xCells;
    j = (cellId / xCells) % yCells;
    k = cellId / (xCells * yCells);
    return true;
  }

  bool ComputePointStructuredIndex(int pointId, int& i, int& j, int& k) const
  {
    if (pointId < 0 || pointId >= this->GetNumberOfPoints() || this->Dimensions[0] <= 0 || this->Dimensions[1] <= 0)
    {
      return false;
    }
    i = pointId % this->Dimensions[0];
    j = (pointId / this->Dimensions[0]) % this->Dimensions[1];
    k = pointId / (this->Dimensions[0] * this->Dimensions[1]);
    return true;
  }

  void Clear()
  {
    this->Dimensions[0] = 0;
    this->Dimensions[1] = 0;
    this->Dimensions[2] = 0;
    this->Points.clear();
    this->Modified();
  }

  void Modified()
  {
    this->MTime = this->NextTime();
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 300000;
    return ++globalTime;
  }

  int Dimensions[3];
  std::vector<vtkVec3> Points;
  unsigned long MTime;
};
