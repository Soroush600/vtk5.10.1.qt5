#include "vtkFloatArray.h"
#include "vtkPolyData.h"

#include <iostream>

static int Expect(bool condition, const char* message)
{
  if (!condition)
  {
    std::cerr << message << std::endl;
    return 1;
  }
  return 0;
}

int main()
{
  vtkPolyData input;
  int p0 = input.AddPoint(0.0, 0.0, 0.0);
  int p1 = input.AddPoint(1.0, 0.0, 0.0);
  int p2 = input.AddPoint(0.0, 1.0, 0.0);
  int p3 = input.AddPoint(0.0, 0.0, 1.0);

  input.AddTriangle(p0, p1, p2);
  input.AddQuad(p0, p1, p2, p3);
  input.AddLine(p0, p3);
  int polylineIds[3] = { p0, p1, p3 };
  input.AddPolyline(3, polylineIds);
  int polygonIds[4] = { p0, p1, p2, p3 };
  input.AddPolygon(4, polygonIds);
  input.AddVertex(p2);
  input.AddPointNormal(vtkMakeVec3(0.0, 0.0, 1.0));

  vtkFloatArray pointScalars;
  pointScalars.InsertNextValue(3.0);
  input.GetPointData()->SetScalars(&pointScalars);

  vtkFloatArray cellScalars;
  cellScalars.InsertNextValue(7.0);
  input.GetCellData()->SetScalars(&cellScalars);

  vtkPolyData output;
  output.AddPoint(9.0, 9.0, 9.0);
  output.AddTriangle(0, 0, 0);
  output.CopyStructure(&input);

  int failed = 0;
  failed |= Expect(output.GetNumberOfPoints() == 4, "CopyStructure should copy all points");
  failed |= Expect(output.GetPoint(3).z == 1.0, "CopyStructure should preserve point coordinates");
  failed |= Expect(output.GetNumberOfTriangles() == 1, "CopyStructure should copy triangles");
  failed |= Expect(output.GetNumberOfQuads() == 1, "CopyStructure should copy quads");
  failed |= Expect(output.GetNumberOfLines() == 1, "CopyStructure should copy lines");
  failed |= Expect(output.GetNumberOfPolylines() == 1, "CopyStructure should copy polylines");
  failed |= Expect(output.GetNumberOfPolygons() == 1, "CopyStructure should copy polygons");
  failed |= Expect(output.GetNumberOfVertices() == 1, "CopyStructure should copy vertices");
  failed |= Expect(output.GetNumberOfCells() == 6, "CopyStructure should copy global cell type order");
  failed |= Expect(output.GetCellType(0) == VTK_TRIANGLE, "CopyStructure should preserve first cell type");
  failed |= Expect(output.GetCellType(5) == VTK_VERTEX, "CopyStructure should preserve last cell type");
  failed |= Expect(output.GetNumberOfPointNormals() == 0, "CopyStructure should not copy point normals");
  failed |= Expect(output.GetPointData()->GetScalars() == 0, "CopyStructure should not copy point data scalars");
  failed |= Expect(output.GetCellData()->GetScalars() == 0, "CopyStructure should not copy cell data scalars");

  return failed;
}
