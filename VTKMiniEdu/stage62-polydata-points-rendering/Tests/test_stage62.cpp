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
  const int marker = polyData.AddPoint(0.5, 0.5, 0.0);
  polyData.AddTriangle(p0, p1, p2);
  polyData.AddLine(p0, p2);
  polyData.AddVertex(marker);

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.BuildBufferObjects();

  if (polyData.GetNumberOfVertices() != 1)
  {
    return Fail("polydata should store one vertex cell");
  }
  if (mapper.GetPointVertexBuffer()->GetNumberOfTuples() != 1)
  {
    return Fail("point vertex buffer should contain the standalone vertex cell");
  }
  if (mapper.GetLastDrawPointVertexCount() != 1)
  {
    return Fail("mapper should report the number of point vertices prepared for drawing");
  }
  if (mapper.GetLineVertexBuffer()->GetNumberOfTuples() != 2)
  {
    return Fail("line rendering from stage61 should stay intact");
  }

  return 0;
}
