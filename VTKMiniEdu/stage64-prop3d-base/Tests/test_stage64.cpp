#include "vtkActor.h"
#include "vtkOpenGLPolyDataMapper.h"
#include "vtkPolyData.h"
#include "vtkProp3D.h"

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
  vtkProp3D* prop3D = &actor;

  if (!prop3D->IsA("vtkProp3D") || !actor.IsA("vtkActor"))
  {
    return Fail("actor should keep vtkActor identity and expose vtkProp3D identity");
  }

  prop3D->GetTransform()->Translate(2.0, 3.0, 4.0);
  const vtkBoundingBox bounds = actor.GetBounds();
  if (!Near(bounds.GetMin().x, 2.0) || !Near(bounds.GetMin().y, 3.0) || !Near(bounds.GetMin().z, 4.0))
  {
    return Fail("actor bounds should use the transform stored on vtkProp3D");
  }

  return 0;
}
