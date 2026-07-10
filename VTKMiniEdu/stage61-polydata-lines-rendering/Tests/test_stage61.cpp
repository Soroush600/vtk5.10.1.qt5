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
  const int p2 = polyData.AddPoint(0.0, 1.0, 0.0);
  polyData.AddTriangle(p0, p1, p2);
  polyData.AddLine(p0, p2);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.BuildBufferObjects();

  if (mapper.GetVertexBuffer()->GetNumberOfTuples() != 3)
  {
    return Fail("triangle vertex buffer should keep triangle vertices");
  }
  if (mapper.GetLineVertexBuffer()->GetNumberOfTuples() != 2)
  {
    return Fail("line vertex buffer should contain the two line endpoints");
  }
  if (mapper.GetLastDrawLineVertexCount() != 2)
  {
    return Fail("mapper should report the number of line vertices prepared for drawing");
  }

  return 0;
}
