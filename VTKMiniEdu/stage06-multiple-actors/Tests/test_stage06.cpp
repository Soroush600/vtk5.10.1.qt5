#include "vtkActor.h"
#include "vtkPolyDataMapper.h"
#include "vtkRenderer.h"
#include "vtkSphereSource.h"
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
  vtkSphereSource sphere;
  sphere.Update();

  vtkPolyDataMapper leftMapper;
  vtkPolyDataMapper centerMapper;
  vtkPolyDataMapper rightMapper;
  leftMapper.SetInputData(sphere.GetOutput());
  centerMapper.SetInputData(sphere.GetOutput());
  rightMapper.SetInputData(sphere.GetOutput());

  vtkActor leftActor;
  vtkActor centerActor;
  vtkActor rightActor;
  leftActor.SetMapper(&leftMapper);
  centerActor.SetMapper(&centerMapper);
  rightActor.SetMapper(&rightMapper);

  leftActor.GetProperty()->SetColor(1.0, 0.2, 0.2);
  centerActor.GetProperty()->SetColor(0.2, 1.0, 0.2);
  rightActor.GetProperty()->SetColor(0.2, 0.4, 1.0);

  leftActor.GetTransform()->Translate(-2.0, 0.0, 0.0);
  centerActor.GetTransform()->Scale(0.8, 0.8, 0.8);
  rightActor.GetTransform()->Translate(2.0, 0.0, 0.0);

  vtkRenderer renderer;
  renderer.AddActor(&leftActor);
  renderer.AddActor(&centerActor);
  renderer.AddActor(&rightActor);

  expect(renderer.GetNumberOfActors() == 3, "renderer should store three actors");
  expect(renderer.GetActor(0) == &leftActor, "renderer should keep first actor order");
  expect(renderer.GetActor(1) == &centerActor, "renderer should keep second actor order");
  expect(renderer.GetActor(2) == &rightActor, "renderer should keep third actor order");
  expect(renderer.GetActor(3) == 0, "renderer should return null for out-of-range actor");

  expect(pointNear(leftActor.GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0)), vtkMakeVec3(-2.0, 0.0, 0.0)),
    "left actor should keep its own transform");
  expect(pointNear(centerActor.GetTransform()->TransformPoint(vtkMakeVec3(1.0, 0.0, 0.0)), vtkMakeVec3(0.8, 0.0, 0.0)),
    "center actor should keep its own transform");
  expect(pointNear(rightActor.GetTransform()->TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0)), vtkMakeVec3(2.0, 0.0, 0.0)),
    "right actor should keep its own transform");

  expect(nearEnough(leftActor.GetProperty()->GetColor().x, 1.0), "left actor should keep red color");
  expect(nearEnough(centerActor.GetProperty()->GetColor().y, 1.0), "center actor should keep green color");
  expect(nearEnough(rightActor.GetProperty()->GetColor().z, 1.0), "right actor should keep blue color");

  return 0;
}
