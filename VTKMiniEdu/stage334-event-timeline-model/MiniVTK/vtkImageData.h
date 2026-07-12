#pragma once

#include "vtkDataSet.h"
#include "vtkTypes.h"

#include <vector>

class vtkImageData : public vtkDataSet
{
public:
  vtkImageData()
    : MTime(this->NextTime())
  {
    this->Dimensions[0] = 0;
    this->Dimensions[1] = 0;
    this->Dimensions[2] = 0;
    this->Origin = vtkMakeVec3(0.0, 0.0, 0.0);
    this->Spacing = vtkMakeVec3(1.0, 1.0, 1.0);
  }

  static vtkImageData* New()
  {
    return new vtkImageData();
  }

  static vtkImageData* SafeDownCast(vtkObjectBase* object)
  {
    if (object && object->IsA("vtkImageData"))
    {
      return static_cast<vtkImageData*>(object);
    }
    return 0;
  }

  void SetDimensions(int x, int y, int z)
  {
    this->Dimensions[0] = x > 0 ? x : 0;
    this->Dimensions[1] = y > 0 ? y : 0;
    this->Dimensions[2] = z > 0 ? z : 0;
    this->Scalars.clear();
    this->Modified();
  }

  int GetDimension(int axis) const
  {
    if (axis < 0 || axis > 2)
    {
      return 0;
    }
    return this->Dimensions[axis];
  }

  void SetOrigin(double x, double y, double z)
  {
    this->Origin = vtkMakeVec3(x, y, z);
    this->Modified();
  }

  vtkVec3 GetOrigin() const
  {
    return this->Origin;
  }

  void SetSpacing(double x, double y, double z)
  {
    this->Spacing = vtkMakeVec3(
      x > 0.0 ? x : 1.0,
      y > 0.0 ? y : 1.0,
      z > 0.0 ? z : 1.0);
    this->Modified();
  }

  vtkVec3 GetSpacing() const
  {
    return this->Spacing;
  }

  vtkVec3 GetPoint(int i, int j, int k) const
  {
    if (i < 0 || j < 0 || k < 0 ||
      i >= this->Dimensions[0] || j >= this->Dimensions[1] || k >= this->Dimensions[2])
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    return vtkMakeVec3(
      this->Origin.x + static_cast<double>(i) * this->Spacing.x,
      this->Origin.y + static_cast<double>(j) * this->Spacing.y,
      this->Origin.z + static_cast<double>(k) * this->Spacing.z);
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
    if (!this->HasValidDimensions())
    {
      return bounds;
    }
    bounds.AddPoint(this->GetPoint(0, 0, 0));
    bounds.AddPoint(this->GetPoint(
      this->Dimensions[0] - 1,
      this->Dimensions[1] - 1,
      this->Dimensions[2] - 1));
    return bounds;
  }

  bool AllocateScalars()
  {
    if (!this->HasValidDimensions())
    {
      this->Scalars.clear();
      return false;
    }
    this->Scalars.assign(static_cast<size_t>(this->GetNumberOfPoints()), 0.0);
    this->Modified();
    return true;
  }

  bool AllocateScalars(int x, int y, int z)
  {
    if (x <= 0 || y <= 0 || z <= 0)
    {
      return false;
    }
    this->SetDimensions(x, y, z);
    return this->AllocateScalars();
  }

  int GetNumberOfScalarValues() const
  {
    return static_cast<int>(this->Scalars.size());
  }

  bool SetScalarValue(int i, int j, int k, double value)
  {
    const int index = this->ComputeScalarIndex(i, j, k);
    if (index < 0 || index >= static_cast<int>(this->Scalars.size()))
    {
      return false;
    }
    this->Scalars[static_cast<size_t>(index)] = value;
    this->Modified();
    return true;
  }

  double GetScalarValue(int i, int j, int k) const
  {
    const int index = this->ComputeScalarIndex(i, j, k);
    if (index < 0 || index >= static_cast<int>(this->Scalars.size()))
    {
      return 0.0;
    }
    return this->Scalars[static_cast<size_t>(index)];
  }

  unsigned long GetMTime() const
  {
    return this->MTime;
  }

  int GetDataObjectType() const
  {
    return VTK_IMAGE_DATA;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkImageData") ||
      this->vtkDataSet::IsA(typeName);
  }

private:
  bool HasValidDimensions() const
  {
    return this->Dimensions[0] > 0 && this->Dimensions[1] > 0 && this->Dimensions[2] > 0;
  }

  int ComputeScalarIndex(int i, int j, int k) const
  {
    if (i < 0 || j < 0 || k < 0 ||
      i >= this->Dimensions[0] || j >= this->Dimensions[1] || k >= this->Dimensions[2])
    {
      return -1;
    }
    return (k * this->Dimensions[1] + j) * this->Dimensions[0] + i;
  }

  void Modified()
  {
    this->MTime = this->NextTime();
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 200000;
    return ++globalTime;
  }

  int Dimensions[3];
  vtkVec3 Origin;
  vtkVec3 Spacing;
  std::vector<double> Scalars;
  unsigned long MTime;
};
