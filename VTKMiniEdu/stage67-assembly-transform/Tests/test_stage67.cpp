#include "vtkActor.h"
#include "vtkAssembly.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"

#include <cmath>
#include <iostream>
#include <string>

namespace
{
int Fail(const std::string& message)
{
  std::cerr << message << std::endl;
  return 1;
}

bool Near(double a, double b)
{
  return std::fabs(a - b) < 1e-9;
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

  vtkActor actor;
  actor.SetMapper(&mapper);
  actor.GetTransform()->Translate(1.0, 0.0, 0.0);

  vtkAssembly assembly;
  assembly.GetTransform()->Translate(0.0, 2.0, 0.0);
  assembly.AddPart(&actor);

  if (!assembly.IsA("vtkAssembly") || !assembly.IsA("vtkProp3D"))
  {
    return Fail("assembly should be a vtkProp3D");
  }
  if (assembly.GetNumberOfParts() != 1 || assembly.GetPart(0) != &actor)
  {
    return Fail("assembly should store child prop3d parts");
  }

  const vtkBoundingBox bounds = assembly.GetBounds();
  if (!Near(bounds.GetMin().x, 1.0) || !Near(bounds.GetMin().y, 2.0))
  {
    return Fail("assembly bounds should include parent and child translations");
  }
  if (!Near(bounds.GetMax().x, 2.0) || !Near(bounds.GetMax().y, 3.0))
  {
    return Fail("assembly bounds should transform the child bounds maximum");
  }

  return 0;
}
