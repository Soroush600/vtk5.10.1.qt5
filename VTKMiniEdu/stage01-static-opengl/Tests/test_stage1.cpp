#include "vtkActor.h"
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

bool nearEnough(double a, double b)
{
  return std::fabs(a - b) < 1e-6;
}
}

int main()
{
  vtkSphereSource sphere;
  sphere.SetRadius(2.0);
  sphere.SetThetaResolution(8);
  sphere.SetPhiResolution(4);
  sphere.Update();

  vtkPolyData* mesh = sphere.GetOutput();
  expect(mesh != 0, "sphere output is null");
  expect(mesh->GetNumberOfPoints() == 26, "sphere should create poles and rings");
  expect(mesh->GetNumberOfTriangles() == 48, "sphere triangle count should match resolution");

  const vtkVec3 first = mesh->GetPoint(0);
  expect(nearEnough(first.x, 0.0) && nearEnough(first.y, 0.0) && nearEnough(first.z, 2.0),
    "first point should be north pole");

  vtkPolyDataMapper mapper;
  mapper.SetInputData(mesh);
  expect(mapper.GetInput() == mesh, "mapper should keep input mesh");

  vtkActor actor;
  actor.SetMapper(&mapper);
  expect(actor.GetMapper() == &mapper, "actor should keep mapper");

  vtkRenderer renderer;
  renderer.AddActor(&actor);
  expect(renderer.GetNumberOfActors() == 1, "renderer should store one actor");

  return 0;
}
