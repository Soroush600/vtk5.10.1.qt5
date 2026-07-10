#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"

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
  int ids[4] = { p0, p1, p2, p3 };
  polyData.AddPolygon(4, ids);

  if (polyData.GetNumberOfPolygons() != 1)
  {
    return Fail("polydata should store one polygon cell");
  }
  if (polyData.GetPolygons()->GetNumberOfIds(0) != 4 ||
      polyData.GetPolygons()->GetId(0, 3) != p3)
  {
    return Fail("polygon cell should preserve all point ids");
  }

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.BuildBufferObjects();

  if (mapper.GetVertexBuffer()->GetNumberOfTuples() != 6)
  {
    return Fail("mapper should fan-triangulate one quad polygon into two triangles");
  }
  if (mapper.GetLastDrawVertexCount() != 6)
  {
    return Fail("mapper should report polygon-generated triangle vertices");
  }

  return 0;
}
