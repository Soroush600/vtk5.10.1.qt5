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
  const int p3 = polyData.AddPoint(2.0, 1.0, 0.0);
  int ids[4] = { p0, p1, p2, p3 };
  polyData.AddPolyline(4, ids);

  if (polyData.GetNumberOfPolylines() != 1)
  {
    return Fail("polydata should store one polyline cell");
  }
  if (polyData.GetPolylines()->GetNumberOfIds(0) != 4 ||
      polyData.GetPolylines()->GetId(0, 3) != p3)
  {
    return Fail("polyline cell should preserve all point ids");
  }

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.BuildBufferObjects();
  if (mapper.GetLineVertexBuffer()->GetNumberOfTuples() != 6)
  {
    return Fail("mapper should expand one four-point polyline into three GL_LINES segments");
  }

  return 0;
}
