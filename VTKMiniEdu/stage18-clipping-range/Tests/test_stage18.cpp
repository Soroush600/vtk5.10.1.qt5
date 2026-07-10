#include "vtkActor.h"
#include "vtkCamera.h"
#include "vtkPolyData.h"
#include "vtkPolyDataMapper.h"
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
}

int main()
{
  vtkPolyData mesh;
  mesh.AddPoint(-1.0, -1.0, -1.0);
  mesh.AddPoint(1.0, 1.0, 1.0);

  vtkPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkCamera* camera = renderer.GetActiveCamera();
  camera->SetPosition(0.0, -10.0, 0.0);
  camera->SetFocalPoint(0.0, 0.0, 0.0);
  camera->SetViewUp(0.0, 0.0, 1.0);
  camera->SetClippingRange(0.1, 100.0);

  renderer.ResetCameraClippingRange();

  double nearPlane = 0.0;
  double farPlane = 0.0;
  camera->GetClippingRange(nearPlane, farPlane);

  expect(nearEnough(nearPlane, 7.0), "near plane should sit before visible bounds");
  expect(nearEnough(farPlane, 13.0), "far plane should sit behind visible bounds");
  expect(nearPlane > 0.0, "near plane should stay positive");
  expect(farPlane > nearPlane, "far plane should be greater than near plane");

  return 0;
}
