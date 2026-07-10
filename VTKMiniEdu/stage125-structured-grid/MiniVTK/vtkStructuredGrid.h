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
