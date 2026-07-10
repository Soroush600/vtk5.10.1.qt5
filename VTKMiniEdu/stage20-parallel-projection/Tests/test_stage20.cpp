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
  expect(!camera.GetParallelProjection(), "camera should default to perspective projection");
  camera.SetParallelProjection(true);
  expect(camera.GetParallelProjection(), "camera should enable parallel projection");
  camera.SetParallelScale(4.0);
  expect(nearEnough(camera.GetParallelScale(), 4.0), "camera should store parallel scale");
  camera.SetParallelScale(-2.0);
  expect(nearEnough(camera.GetParallelScale(), 4.0), "camera should ignore invalid parallel scale");

  vtkPolyData mesh;
  mesh.AddPoint(-1.0, -3.0, -2.0);
  mesh.AddPoint(1.0, 3.0, 2.0);

  vtkPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);
  renderer.GetActiveCamera()->SetParallelProjection(true);
  renderer.GetActiveCamera()->SetParallelScale(1.0);
  renderer.ResetCamera();

  expect(renderer.GetActiveCamera()->GetParallelProjection(), "ResetCamera should keep parallel mode");
  expect(nearEnough(renderer.GetActiveCamera()->GetParallelScale(), 2.4),
    "ResetCamera should derive parallel scale from visible bounds height");

  return 0;
}
