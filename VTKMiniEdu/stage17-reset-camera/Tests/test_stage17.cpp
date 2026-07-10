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
  mesh.AddPoint(-1.0, -2.0, -3.0);
  mesh.AddPoint(3.0, 4.0, 5.0);

  vtkPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);
  actor.GetTransform()->Translate(10.0, 0.0, 0.0);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkCamera* camera = renderer.GetActiveCamera();
  camera->SetPosition(100.0, 100.0, 100.0);
  camera->SetFocalPoint(0.0, 0.0, 0.0);
  camera->SetViewUp(0.0, 0.0, 1.0);

  renderer.ResetCamera();

  const vtkVec3 focalPoint = camera->GetFocalPoint();
  expect(nearEnough(focalPoint.x, 11.0), "ResetCamera should focus bounds center x");
  expect(nearEnough(focalPoint.y, 1.0), "ResetCamera should focus bounds center y");
  expect(nearEnough(focalPoint.z, 1.0), "ResetCamera should focus bounds center z");

  const vtkVec3 position = camera->GetPosition();
  expect(nearEnough(position.x, 11.0), "ResetCamera should keep camera on center x");
  expect(nearEnough(position.z, 1.0), "ResetCamera should keep camera on center z");
  expect(position.y < focalPoint.y, "ResetCamera should place camera in front of bounds");
  expect(camera->GetDistance() > 8.0, "ResetCamera should back away enough to see bounds");

  return 0;
}
