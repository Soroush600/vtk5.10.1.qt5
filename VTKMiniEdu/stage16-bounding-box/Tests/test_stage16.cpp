#include "vtkActor.h"
#include "vtkBoundingBox.h"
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
  mesh.AddPoint(2.0, 3.0, 4.0);

  vtkBoundingBox dataBounds = mesh.GetBounds();
  expect(nearEnough(dataBounds.GetMin().x, -1.0), "polydata min x should match");
  expect(nearEnough(dataBounds.GetMin().y, -2.0), "polydata min y should match");
  expect(nearEnough(dataBounds.GetMin().z, -3.0), "polydata min z should match");
  expect(nearEnough(dataBounds.GetMax().x, 2.0), "polydata max x should match");
  expect(nearEnough(dataBounds.GetMax().y, 3.0), "polydata max y should match");
  expect(nearEnough(dataBounds.GetMax().z, 4.0), "polydata max z should match");

  vtkPolyDataMapper mapper;
  mapper.SetInputData(&mesh);

  vtkActor actor;
  actor.SetMapper(&mapper);
  actor.GetTransform()->Translate(10.0, 0.0, 0.0);

  vtkBoundingBox actorBounds = actor.GetBounds();
  expect(nearEnough(actorBounds.GetMin().x, 9.0), "actor bounds should include transform min x");
  expect(nearEnough(actorBounds.GetMax().x, 12.0), "actor bounds should include transform max x");

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkActor secondActor;
  secondActor.SetMapper(&mapper);
  secondActor.GetTransform()->Translate(-10.0, 0.0, 0.0);
  renderer.AddActor(&secondActor);

  vtkBoundingBox sceneBounds = renderer.ComputeVisiblePropBounds();
  expect(nearEnough(sceneBounds.GetMin().x, -11.0), "renderer bounds should merge first actor min");
  expect(nearEnough(sceneBounds.GetMax().x, 12.0), "renderer bounds should merge second actor max");

  return 0;
}
