#include "vtkLight.h"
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

bool pointNear(vtkVec3 a, vtkVec3 b)
{
  return nearEnough(a.x, b.x) && nearEnough(a.y, b.y) && nearEnough(a.z, b.z);
}
}

int main()
{
  vtkLight light;
  light.SetPosition(1.0, 2.0, 3.0);
  light.SetColor(0.8, 0.7, 0.6);
  light.SetIntensity(0.5);

  expect(pointNear(light.GetPosition(), vtkMakeVec3(1.0, 2.0, 3.0)),
    "light should store position");
  expect(pointNear(light.GetColor(), vtkMakeVec3(0.8, 0.7, 0.6)),
    "light should store color");
  expect(nearEnough(light.GetIntensity(), 0.5),
    "light should store intensity");

  vtkRenderer renderer;
  expect(renderer.GetNumberOfLights() == 0, "renderer should start with no lights");
  renderer.AddLight(&light);
  expect(renderer.GetNumberOfLights() == 1, "renderer should store one light");
  expect(renderer.GetLight(0) == &light, "renderer should return added light");
  expect(renderer.GetLight(1) == 0, "renderer should return null for out-of-range light");

  vtkLight secondLight;
  secondLight.SetPosition(-1.0, 0.0, 2.0);
  renderer.AddLight(&secondLight);
  expect(renderer.GetNumberOfLights() == 2, "renderer should store two lights");
  expect(renderer.GetLight(1) == &secondLight, "renderer should keep light order");

  return 0;
}
