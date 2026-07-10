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

  vtkOpenGLPolyDataMapper mapper;
  mapper.SetInputData(&polyData);
  mapper.BuildBufferObjects();

  if (mapper.GetNumberOfMappedVertexIds() != 3)
  {
    return Fail("one triangle should produce three mapped render vertices");
  }
  if (mapper.GetInputPointIdForVertex(0) != p0 ||
      mapper.GetInputPointIdForVertex(1) != p1 ||
      mapper.GetInputPointIdForVertex(2) != p2)
  {
    return Fail("render vertices should map back to original point ids");
  }
  if (mapper.GetInputCellIdForVertex(0) != 0 ||
      mapper.GetInputCellIdForVertex(1) != 0 ||
      mapper.GetInputCellIdForVertex(2) != 0)
  {
    return Fail("triangle render vertices should map back to the triangle cell id");
  }
  if (mapper.GetInputPointIdForVertex(3) != -1 || mapper.GetInputCellIdForVertex(3) != -1)
  {
    return Fail("invalid render vertex ids should return -1");
  }

  return 0;
}
