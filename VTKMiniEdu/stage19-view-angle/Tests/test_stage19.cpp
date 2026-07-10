#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkPolyData.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderer.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

namespace
{
void expect(bool value, const char* message)
{
  if (!value)
  {
    std::cerr << message << std::endl;
    std::exit(1);
  }
}

bool nearEnough(double a, double b)
{
  return std::fabs(a - b) < 1e-6;
}
}

int main()
{
  vtkCamera camera;
  expect(nearEnough(camera.GetViewAngle(), 35.0), "default view angle should match render window");
  camera.SetViewAngle(20.0);
  expect(nearEnough(camera.GetViewAngle(), 20.0), "camera should store view angle");
  camera.SetViewAngle(-10.0);
  expect(nearEnough(camera.GetViewAngle(), 20.0), "camera should ignore invalid view angle");

  vtkPolyData mesh;
  mesh.AddPoint(-1.0, -1.0, -1.0);
  mesh.AddPoint(1.0, 1.0, 1.0);

  vtkPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer wideRenderer;
  wideRenderer.AddActor(&actor);
  wideRenderer.GetActiveCamera()->SetViewAngle(60.0);
  wideRenderer.ResetCamera();
  const double wideDistance = wideRenderer.GetActiveCamera()->GetDistance();

  vtkRenderer narrowRenderer;
  narrowRenderer.AddActor(&actor);
  narrowRenderer.GetActiveCamera()->SetViewAngle(20.0);
  narrowRenderer.ResetCamera();
  const double narrowDistance = narrowRenderer.GetActiveCamera()->GetDistance();

  expect(narrowDistance > wideDistance, "narrow view angle should place camera farther away");

  return 0;
}
