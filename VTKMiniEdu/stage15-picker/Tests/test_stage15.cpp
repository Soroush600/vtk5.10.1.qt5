#include "vtkActor.h"
#include "vtkPicker.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderer.h"
#include "vtkSphereSource.h"
#include "vtkTypes.h"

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
}

int main()
{
  vtkSphereSource sphere;
  sphere.SetRadius(1.0);
  sphere.Update();

  vtkPolyDataMapper mapper;
  mapper.SetInputData(sphere.GetOutput());

  vtkActor actor;
  actor.SetMapper(&mapper);
  actor.GetTransform()->Translate(2.0, 0.0, 0.0);

  vtkRenderer renderer;
  renderer.AddActor(&actor);

  vtkPicker picker;
  const int hit = picker.PickRay(vtkMakeVec3(2.0, -5.0, 0.0), vtkMakeVec3(0.0, 1.0, 0.0), &renderer);
  expect(hit == 1, "ray through translated actor should hit");
  expect(picker.GetActor() == &actor, "picker should store picked actor");

  const int miss = picker.PickRay(vtkMakeVec3(-5.0, -5.0, 0.0), vtkMakeVec3(0.0, 1.0, 0.0), &renderer);
  expect(miss == 0, "ray away from actor should miss");
  expect(picker.GetActor() == 0, "picker should clear actor on miss");

  return 0;
}
