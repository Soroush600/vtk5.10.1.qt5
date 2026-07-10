#include "vtkPolyData.h"
#include "vtkTypes.h"

#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}
}

int main()
{
  vtkPolyData polyData;
  const int p0 = polyData.AddPoint(0.0, 0.0, 0.0);
  const int p1 = polyData.AddPoint(1.0, 0.0, 0.0);
  const int p2 = polyData.AddPoint(1.0, 1.0, 0.0);
  const int p3 = polyData.AddPoint(0.0, 1.0, 0.0);

  polyData.AddVertex(p0);
  polyData.AddLine(p0, p1);
  int polylineIds[3] = { p0, p1, p2 };
  polyData.AddPolyline(3, polylineIds);
  polyData.AddTriangle(p0, p1, p2);
  polyData.AddQuad(p0, p1, p2, p3);
  int polygonIds[4] = { p0, p1, p2, p3 };
  polyData.AddPolygon(4, polygonIds);

  if (polyData.GetNumberOfCells() != 6)
  {
    return Fail("polydata should track total cell count in insertion order");
  }
  const int expectedTypes[6] = {
    VTK_VERTEX,
    VTK_LINE,
    VTK_POLY_LINE,
    VTK_TRIANGLE,
    VTK_QUAD,
    VTK_POLYGON
  };
  for (int i = 0; i < 6; ++i)
  {
    if (polyData.GetCellType(i) != expectedTypes[i])
    {
      return Fail("polydata should preserve inserted cell types by global cell id");
    }
  }
  if (polyData.GetCellType(-1) != VTK_EMPTY_CELL || polyData.GetCellType(6) != VTK_EMPTY_CELL)
  {
    return Fail("invalid cell ids should report VTK_EMPTY_CELL");
  }

  polyData.Clear();
  if (polyData.GetNumberOfCells() != 0)
  {
    return Fail("clear should remove cell type records");
  }

  return 0;
}
