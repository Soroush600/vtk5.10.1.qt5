#include "vtkPolyData.h"
#include "vtkPolyDataNormals.h"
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
  vtkPolyData mesh;
  const int a = mesh.AddPoint(0.0, 0.0, 0.0);
  const int b = mesh.AddPoint(1.0, 0.0, 0.0);
  const int c = mesh.AddPoint(0.0, 1.0, 0.0);
  mesh.AddTriangle(a, b, c);

  expect(mesh.GetNumberOfPointNormals() == 0, "mesh should start without point normals");

  vtkPolyDataNormals normals;
  normals.SetInputData(&mesh);
  normals.Update();

  vtkPolyData* output = normals.GetOutput();
  expect(output != 0, "normals filter should produce output");
  expect(output->GetNumberOfPoints() == 3, "normals filter should copy points");
  expect(output->GetNumberOfTriangles() == 1, "normals filter should copy triangles");
  expect(output->GetNumberOfPointNormals() == 3, "normals filter should create one normal per point");
  expect(pointNear(output->GetPointNormal(0), vtkMakeVec3(0.0, 0.0, 1.0)),
    "first point normal should face +Z");
  expect(pointNear(output->GetPointNormal(1), vtkMakeVec3(0.0, 0.0, 1.0)),
    "second point normal should face +Z");
  expect(pointNear(output->GetPointNormal(2), vtkMakeVec3(0.0, 0.0, 1.0)),
    "third point normal should face +Z");

  return 0;
}
