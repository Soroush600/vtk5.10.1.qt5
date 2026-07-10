#include "vtkPolyDataMapper.h"
#include "vtkPolyDataNormals.h"
#include "vtkSphereSource.h"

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
  sphere.SetThetaResolution(8);
  sphere.SetPhiResolution(4);

  vtkPolyDataNormals normals;
  normals.SetInputConnection(sphere.GetOutputPort());

  vtkPolyDataMapper mapper;
  mapper.SetInputConnection(normals.GetOutputPort());

  mapper.Update();

  vtkPolyData* mappedData = mapper.GetInput();
  expect(mappedData != 0, "mapper should pull data through pipeline connection");
  expect(mappedData->GetNumberOfPoints() == 26, "pipeline should update sphere source");
  expect(mappedData->GetNumberOfTriangles() == 48, "pipeline should preserve sphere triangles");
  expect(mappedData->GetNumberOfPointNormals() == mappedData->GetNumberOfPoints(),
    "pipeline should update normals filter before mapper uses data");

  return 0;
}
