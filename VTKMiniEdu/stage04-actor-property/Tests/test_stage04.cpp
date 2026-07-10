#include "vtkActor.h"
#include "vtkPolyDataMapper.h"
#include "vtkProperty.h"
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
  vtkActor actor;
  vtkProperty* property = actor.GetProperty();
  expect(property != 0, "actor should create a default property");

  property->SetColor(0.25, 0.50, 0.75);
  expect(nearEnough(property->GetColor().x, 0.25), "property should store red color");
  expect(nearEnough(property->GetColor().y, 0.50), "property should store green color");
  expect(nearEnough(property->GetColor().z, 0.75), "property should store blue color");

  property->SetRepresentationToWireframe();
  expect(property->GetRepresentation() == vtkProperty::Wireframe,
    "property should switch to wireframe representation");

  property->SetRepresentationToPoints();
  expect(property->GetRepresentation() == vtkProperty::Points,
    "property should switch to points representation");

  property->SetRepresentationToSurface();
  expect(property->GetRepresentation() == vtkProperty::Surface,
    "property should switch back to surface representation");

  property->SetLineWidth(3.0);
  property->SetPointSize(5.0);
  expect(nearEnough(property->GetLineWidth(), 3.0), "property should store line width");
  expect(nearEnough(property->GetPointSize(), 5.0), "property should store point size");

  vtkSphereSource sphere;
  sphere.Update();

  vtkPolyDataMapper mapper;
  mapper.SetInputData(sphere.GetOutput());

  actor.SetMapper(&mapper);

  vtkRenderer renderer;
  renderer.AddActor(&actor);
  expect(renderer.GetNumberOfActors() == 1, "renderer should store actor with property");

  return 0;
}
