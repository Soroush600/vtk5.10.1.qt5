#include "vtkActor.h"
#include "vtkMatrix4x4.h"
#include "vtkTransform.h"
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
  vtkMatrix4x4 identity;
  expect(nearEnough(identity.GetElement(0, 0), 1.0), "identity matrix should have 1 on diagonal");
  expect(nearEnough(identity.GetElement(1, 1), 1.0), "identity matrix should have 1 on diagonal");
  expect(nearEnough(identity.GetElement(2, 2), 1.0), "identity matrix should have 1 on diagonal");
  expect(nearEnough(identity.GetElement(3, 3), 1.0), "identity matrix should have 1 on diagonal");

  vtkTransform transform;
  transform.Translate(1.0, 2.0, 3.0);
  expect(pointNear(transform.TransformPoint(vtkMakeVec3(0.0, 0.0, 0.0)), vtkMakeVec3(1.0, 2.0, 3.0)),
    "translate should move origin");

  transform.Identity();
  transform.Scale(2.0, 3.0, 4.0);
  expect(pointNear(transform.TransformPoint(vtkMakeVec3(1.0, 1.0, 1.0)), vtkMakeVec3(2.0, 3.0, 4.0)),
    "scale should multiply point components");

  transform.Identity();
  transform.RotateZ(90.0);
  expect(pointNear(transform.TransformPoint(vtkMakeVec3(1.0, 0.0, 0.0)), vtkMakeVec3(0.0, 1.0, 0.0)),
    "rotate z should rotate x axis to y axis");

  vtkActor actor;
  vtkTransform* actorTransform = actor.GetTransform();
  expect(actorTransform != 0, "actor should provide default transform");
  actorTransform->Translate(3.0, 0.0, 0.0);
  expect(pointNear(actorTransform->TransformPoint(vtkMakeVec3(1.0, 0.0, 0.0)), vtkMakeVec3(4.0, 0.0, 0.0)),
    "actor transform should be editable");

  return 0;
}
