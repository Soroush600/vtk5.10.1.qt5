#include "vtkCamera.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkRenderer.h"
#include "vtkTypes.h"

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

bool pointNear(vtkVec3 a, vtkVec3 b)
{
  return nearEnough(a.x, b.x) && nearEnough(a.y, b.y) && nearEnough(a.z, b.z);
}
}

int main()
{
  vtkCamera camera;
  camera.SetPosition(0.0, -6.0, 2.0);
  camera.SetFocalPoint(0.0, 0.0, 0.0);
  camera.SetViewUp(0.0, 0.0, 1.0);

  expect(pointNear(camera.GetPosition(), vtkMakeVec3(0.0, -6.0, 2.0)),
    "camera should store explicit position");
  expect(pointNear(camera.GetFocalPoint(), vtkMakeVec3(0.0, 0.0, 0.0)),
    "camera should store explicit focal point");
  expect(pointNear(camera.GetViewUp(), vtkMakeVec3(0.0, 0.0, 1.0)),
    "camera should store explicit view up");

  const double startDistance = camera.GetDistance();
  camera.Dolly(2.0);
  expect(nearEnough(camera.GetDistance(), startDistance / 2.0),
    "dolly should move position closer to focal point");
  expect(pointNear(camera.GetFocalPoint(), vtkMakeVec3(0.0, 0.0, 0.0)),
    "dolly should keep focal point fixed");

  vtkRenderer renderer;
  vtkCamera* activeCamera = renderer.GetActiveCamera();
  activeCamera->SetPosition(0.0, -6.0, 0.0);
  activeCamera->SetFocalPoint(0.0, 0.0, 0.0);
  activeCamera->SetViewUp(0.0, 0.0, 1.0);

  const vtkVec3 beforeDrag = activeCamera->GetPosition();
  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);
  style.OnLeftButtonDown(10, 10);
  style.OnMouseMove(30, 10);
  style.OnLeftButtonUp(30, 10);

  const vtkVec3 afterDrag = activeCamera->GetPosition();
  expect(!pointNear(afterDrag, beforeDrag),
    "trackball drag should orbit camera position around focal point");
  expect(pointNear(activeCamera->GetFocalPoint(), vtkMakeVec3(0.0, 0.0, 0.0)),
    "trackball orbit should keep focal point fixed");

  return 0;
}
