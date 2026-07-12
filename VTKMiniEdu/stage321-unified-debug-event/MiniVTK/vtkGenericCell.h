#pragma once

#include "vtkBoundingBox.h"
#include "vtkHexahedron.h"
#include "vtkTetra.h"
#include "vtkTypes.h"

#include <vector>

class vtkGenericCell
{
public:
  vtkGenericCell()
    : CellType(VTK_EMPTY_CELL)
  {
  }

  bool SetCell(const vtkTetra* tetra)
  {
    if (!tetra)
    {
      this->Clear();
      return false;
    }
    this->CellType = tetra->GetCellType();
    this->Points.clear();
    for (int i = 0; i < tetra->GetNumberOfPoints(); ++i)
    {
      this->Points.push_back(tetra->GetPoint(i));
    }
    return true;
  }

  bool SetCell(const vtkHexahedron* hexahedron)
  {
    if (!hexahedron)
    {
      this->Clear();
      return false;
    }
    this->CellType = hexahedron->GetCellType();
    this->Points.clear();
    for (int i = 0; i < hexahedron->GetNumberOfPoints(); ++i)
    {
      this->Points.push_back(hexahedron->GetPoint(i));
    }
    return true;
  }

  int GetCellType() const
  {
    return this->CellType;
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

  vtkBoundingBox GetBounds() const
  {
    vtkBoundingBox bounds;
    for (size_t i = 0; i < this->Points.size(); ++i)
    {
      bounds.AddPoint(this->Points[i]);
    }
    return bounds;
  }

  vtkVec3 GetCenter() const
  {
    if (this->Points.empty())
    {
      return vtkMakeVec3(0.0, 0.0, 0.0);
    }
    vtkVec3 sum = vtkMakeVec3(0.0, 0.0, 0.0);
    for (size_t i = 0; i < this->Points.size(); ++i)
    {
      sum = vtkAdd(sum, this->Points[i]);
    }
    return vtkScale(sum, 1.0 / static_cast<double>(this->Points.size()));
  }

private:
  void Clear()
  {
    this->CellType = VTK_EMPTY_CELL;
    this->Points.clear();
  }

  int CellType;
  std::vector<vtkVec3> Points;
};
