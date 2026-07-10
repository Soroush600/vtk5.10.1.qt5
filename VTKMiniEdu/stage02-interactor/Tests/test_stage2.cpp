#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkInteractorStyleTrackballCamera.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderer.h"
#include "vtkSphereSource.h"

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

bool changed(double a, double b)
{
  return std::fabs(a - b) > 1e-6;
}
}

int main()
{
  vtkSphereSource sphere;
  sphere.Update();

  vtkPolyDataMapper mapper;
  mapper.SetInputData(sphere.GetOutput());

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkCamera* camera = renderer.GetActiveCamera();
  const double startAzimuth = camera->GetAzimuth();
  const double startElevation = camera->GetElevation();
  const double startDistance = camera->GetDistance();

  vtkInteractorStyleTrackballCamera style;
  style.SetRenderer(&renderer);
  style.OnLeftButtonDown(10, 10);
  style.OnMouseMove(30, 5);
  style.OnLeftButtonUp(30, 5);
  style.OnMouseWheelForward();

  expect(changed(camera->GetAzimuth(), startAzimuth), "drag should change camera azimuth");
  expect(changed(camera->GetElevation(), startElevation), "drag should change camera elevation");
  expect(camera->GetDistance() < startDistance, "wheel forward should dolly camera in");

  return 0;
}

