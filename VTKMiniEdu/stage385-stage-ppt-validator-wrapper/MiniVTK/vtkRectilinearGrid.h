#pragma once

#include "vtkDataSet.h"
#include "vtkTypes.h"

#include <vector>

class vtkRectilinearGrid : public vtkDataSet
{
public:
  vtkRectilinearGrid()
    : MTime(this->NextTime())
  {
    this->Dimensions[0] = 0;
    this->Dimensions[1] = 0;
    this->Dimensions[2] = 0;
  }

  static vtkRectilinearGrid* New()
  {
    return new vtkRectilinearGrid();
  }

  static vtkRectilinearGrid* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkRectilinearGrid"))
    {
      return static_cast<vtkRectilinearGrid*>(object);
    }
    return 0;
  }

  bool AllocateCoordinates(int x, int y, int z)
  {
    if (x <= 0 || y <= 0 || z <= 0)
    {
      this->Clear();
      return false;
    }
    this->Dimensions[0] = x;
    this->Dimensions[1] = y;
    this->Dimensions[2] = z;
    this->XCoordinates.assign(static_cast<size_t>(x), 0.0);
    this->YCoordinates.assign(static_cast<size_t>(y), 0.0);
    this->ZCoordinates.assign(static_cast<size_t>(z), 0.0);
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

  bool SetXCoordinate(int index, double value)
  {
    return this->SetCoordinateValue(this->XCoordinates, index, value);
  }

  bool SetYCoordinate(int index, double value)
  {
    return this->SetCoordinateValue(this->YCoordinates, index, value);
  }

  bool SetZCoordinate(int index, double value)
  {
    return this->SetCoordinateValue(this->ZCoordinates, index, value);
  }

  double GetXCoordinate(int index) const
  {
    return this->GetCoordinateValue(this->XCoordinates, index);
  }

  double GetYCoordinate(int index) const
  {
    return this->GetCoordinateValue(this->YCoordinates, index);
  }

  double GetZCoordinate(int index) const
  {
    return this->GetCoordinateValue(this->ZCoordinates, index);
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

  vtkVec3 GetPoint(int i, int j, int k) const
  {
    if (this->ComputePointId(i, j, k) < 0)
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return vtkMakeVec3(
      this->XCoordinates[static_cast<size_t>(i)],
      this->YCoordinates[static_cast<size_t>(j)],
      this->ZCoordinates[static_cast<size_t>(k)]);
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
    return this->GetCellDimension(0) * this->GetCellDimension(1) * this->GetCellDimension(2);
  }

  vtkBoundingBox GetBounds() const
  {
    vtkBoundingBox bounds;
    if (!this->HasValidDimensions())
    {
      return bounds;
    }
    bounds.AddPoint(vtkMakeVec3(
      this->FindMinimum(this->XCoordinates),
      this->FindMinimum(this->YCoordinates),
      this->FindMinimum(this->ZCoordinates)));
    bounds.AddPoint(vtkMakeVec3(
      this->FindMaximum(this->XCoordinates),
      this->FindMaximum(this->YCoordinates),
      this->FindMaximum(this->ZCoordinates)));
    return bounds;
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  int GetDataObjectType() const
  {
    return VTK_RECTILINEAR_GRID;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkRectilinearGrid") ||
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

  bool SetCoordinateValue(std::vector<double>& coordinates, int index, double value)
  {
    if (index < 0 || index >= static_cast<int>(coordinates.size()))
    {
      return false;
    }
    coordinates[static_cast<size_t>(index)] = value;
    this->Modified();
    return true;
  }

  double GetCoordinateValue(const std::vector<double>& coordinates, int index) const
  {
    if (index < 0 || index >= static_cast<int>(coordinates.size()))
    {
      return 0.0;
    }
    return coordinates[static_cast<size_t>(index)];
  }

  double FindMinimum(const std::vector<double>& values) const
  {
    double result = values.empty() ? 0.0 : values[0];
    for (size_t i = 1; i < values.size(); ++i)
    {
      if (values[i] < result)
      {
        result = values[i];
      }
    }
    return result;
  }

  double FindMaximum(const std::vector<double>& values) const
  {
    double result = values.empty() ? 0.0 : values[0];
    for (size_t i = 1; i < values.size(); ++i)
    {
      if (values[i] > result)
      {
        result = values[i];
      }
    }
    return result;
  }

  void Clear()
  {
    this->Dimensions[0] = 0;
    this->Dimensions[1] = 0;
    this->Dimensions[2] = 0;
    this->XCoordinates.clear();
    this->YCoordinates.clear();
    this->ZCoordinates.clear();
    this->Modified();
  }

  void Modified()
  {
    this->MTime = this->NextTime();
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 310000;
    return ++globalTime;
  }

  int Dimensions[3];
  std::vector<double> XCoordinates;
  std::vector<double> YCoordinates;
  std::vector<double> ZCoordinates;
  unsigned long MTime;
};
