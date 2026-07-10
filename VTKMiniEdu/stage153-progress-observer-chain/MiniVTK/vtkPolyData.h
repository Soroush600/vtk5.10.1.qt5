#pragma once

#include "vtkBoundingBox.h"
#include "vtkCellArray.h"
#include "vtkCellData.h"
#include "vtkDataSet.h"
#include "vtkPointData.h"
#include "vtkTypes.h"

#include <array>
#include <vector>

class vtkPolyData : public vtkDataSet
{
public:
  vtkPolyData()
    : MTime(this->NextTime())
    , BoundsCache()
    , BoundsCacheValid(false)
    , BoundsBuildTime(0)
    , BoundsComputeCount(0)
    , PointData()
    , CellData()
  {
    this->PointData.SetModifiedCallback(&vtkPolyData::ModifiedCallback, this);
    this->CellData.SetModifiedCallback(&vtkPolyData::ModifiedCallback, this);
  }

  ~vtkPolyData()
  {
    this->ClearOwnedAttributeArrays();
  }

  void Clear()
  {
    this->Points.clear();
    this->Triangles.clear();
    this->Quads.clear();
    this->Lines.clear();
    this->LineCells.Reset();
    this->PolylineCells.Reset();
    this->PolygonCells.Reset();
    this->Vertices.clear();
    this->CellTypes.clear();
    this->PointNormals.clear();
    this->Modified();
  }

  int AddPoint(double x, double y, double z)
  {
    this->Points.push_back(vtkMakeVec3(x, y, z));
    this->Modified();
    return static_cast<int>(this->Points.size() - 1);
  }

  void AddTriangle(int a, int b, int c)
  {
    this->Triangles.push_back({ { a, b, c } });
    this->CellTypes.push_back(VTK_TRIANGLE);
    this->Modified();
  }

  void AddQuad(int a, int b, int c, int d)
  {
    this->Quads.push_back({ { a, b, c, d } });
    this->CellTypes.push_back(VTK_QUAD);
    this->Modified();
  }

  void AddLine(int a, int b)
  {
    this->Lines.push_back({ { a, b } });
    int ids[2] = { a, b };
    this->LineCells.InsertNextCell(2, ids);
    this->CellTypes.push_back(VTK_LINE);
    this->Modified();
  }

  void AddPolyline(int numberOfIds, const int* ids)
  {
    this->PolylineCells.InsertNextCell(numberOfIds, ids);
    this->CellTypes.push_back(VTK_POLY_LINE);
    this->Modified();
  }

  void AddPolygon(int numberOfIds, const int* ids)
  {
    this->PolygonCells.InsertNextCell(numberOfIds, ids);
    this->CellTypes.push_back(VTK_POLYGON);
    this->Modified();
  }

  void AddVertex(int pointId)
  {
    this->Vertices.push_back(pointId);
    this->CellTypes.push_back(VTK_VERTEX);
    this->Modified();
  }

  int GetNumberOfPoints() const { return static_cast<int>(this->Points.size()); }
  int GetNumberOfTriangles() const { return static_cast<int>(this->Triangles.size()); }
  int GetNumberOfQuads() const { return static_cast<int>(this->Quads.size()); }
  int GetNumberOfLines() const { return static_cast<int>(this->Lines.size()); }
  int GetNumberOfPolylines() const { return this->PolylineCells.GetNumberOfCells(); }
  int GetNumberOfPolygons() const { return this->PolygonCells.GetNumberOfCells(); }
  int GetNumberOfVertices() const { return static_cast<int>(this->Vertices.size()); }
  int GetNumberOfCells() const { return static_cast<int>(this->CellTypes.size()); }

  void CopyStructure(const vtkPolyData* input)
  {
    this->Points.clear();
    this->Triangles.clear();
    this->Quads.clear();
    this->Lines.clear();
    this->LineCells.Reset();
    this->PolylineCells.Reset();
    this->PolygonCells.Reset();
    this->Vertices.clear();
    this->CellTypes.clear();
    this->PointNormals.clear();

    if (!input)
    {
      this->Modified();
      return;
    }

    this->Points = input->Points;
    this->Triangles = input->Triangles;
    this->Quads = input->Quads;
    this->Lines = input->Lines;
    this->LineCells = input->LineCells;
    this->PolylineCells = input->PolylineCells;
    this->PolygonCells = input->PolygonCells;
    this->Vertices = input->Vertices;
    this->CellTypes = input->CellTypes;
    this->Modified();
  }

  void ShallowCopy(const vtkPolyData* input)
  {
    this->ClearOwnedAttributeArrays();
    this->CopyStructure(input);
    this->PointData.ShallowCopy(input ? input->GetPointData() : 0);
    this->CellData.ShallowCopy(input ? input->GetCellData() : 0);
    this->Modified();
  }

  void DeepCopy(const vtkPolyData* input)
  {
    this->ClearOwnedAttributeArrays();
    this->CopyStructure(input);
    this->PointData.DeepCopy(input ? input->GetPointData() : 0, &this->OwnedAttributeArrays);
    this->CellData.DeepCopy(input ? input->GetCellData() : 0, &this->OwnedAttributeArrays);
    this->Modified();
  }

  int GetCellType(int cellId) const
  {
    if (cellId < 0 || cellId >= static_cast<int>(this->CellTypes.size()))
    {
      return VTK_EMPTY_CELL;
    }
    return this->CellTypes[static_cast<size_t>(cellId)];
  }
  vtkVec3 GetPoint(int index) const { return this->Points[static_cast<size_t>(index)]; }
  const std::array<int, 3>& GetTriangle(int index) const { return this->Triangles[static_cast<size_t>(index)]; }
  const std::array<int, 4>& GetQuad(int index) const { return this->Quads[static_cast<size_t>(index)]; }
  const std::array<int, 2>& GetLine(int index) const { return this->Lines[static_cast<size_t>(index)]; }
  int GetVertex(int index) const { return this->Vertices[static_cast<size_t>(index)]; }
  vtkCellArray* GetLines() { return &this->LineCells; }
  const vtkCellArray* GetLines() const { return &this->LineCells; }
  vtkCellArray* GetPolylines() { return &this->PolylineCells; }
  const vtkCellArray* GetPolylines() const { return &this->PolylineCells; }
  vtkCellArray* GetPolygons() { return &this->PolygonCells; }
  const vtkCellArray* GetPolygons() const { return &this->PolygonCells; }

  void AddPointNormal(vtkVec3 normal)
  {
    this->PointNormals.push_back(normal);
    this->Modified();
  }

  void ClearPointNormals()
  {
    this->PointNormals.clear();
    this->Modified();
  }

  void Modified()
  {
    this->vtkObject::Modified();
    this->BoundsCacheValid = false;
  }

  unsigned long GetMTime() const
  {
    return this->vtkObject::GetMTime();
  }

  vtkPointData* GetPointData()
  {
    return &this->PointData;
  }

  vtkCellData* GetCellData()
  {
    return &this->CellData;
  }

  const vtkPointData* GetPointData() const
  {
    return &this->PointData;
  }

  const vtkCellData* GetCellData() const
  {
    return &this->CellData;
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
    this->BoundsBuildTime = this->vtkObject::NextTime();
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

  int GetDataObjectType() const
  {
    return VTK_POLY_DATA;
  }

  bool IsA(const char* typeName) const
  {
    return this->StringEquals(typeName, "vtkPolyData") ||
      this->vtkDataSet::IsA(typeName);
  }

private:
  void ClearOwnedAttributeArrays()
  {
    for (size_t i = 0; i < this->OwnedAttributeArrays.size(); ++i)
    {
      delete this->OwnedAttributeArrays[i];
    }
    this->OwnedAttributeArrays.clear();
  }

  static void ModifiedCallback(void* self)
  {
    static_cast<vtkPolyData*>(self)->Modified();
  }

  static unsigned long NextTime()
  {
    static unsigned long globalTime = 0;
    return ++globalTime;
  }

  std::vector<vtkVec3> Points;
  std::vector<std::array<int, 3> > Triangles;
  std::vector<std::array<int, 4> > Quads;
  std::vector<std::array<int, 2> > Lines;
  vtkCellArray LineCells;
  vtkCellArray PolylineCells;
  vtkCellArray PolygonCells;
  std::vector<int> Vertices;
  std::vector<int> CellTypes;
  std::vector<vtkVec3> PointNormals;
  unsigned long MTime;
  mutable vtkBoundingBox BoundsCache;
  mutable bool BoundsCacheValid;
  mutable unsigned long BoundsBuildTime;
  mutable int BoundsComputeCount;
  vtkPointData PointData;
  vtkCellData CellData;
  std::vector<vtkDataArray*> OwnedAttributeArrays;
};
